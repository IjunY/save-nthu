#include "Level.h"
#include "AreaAttack.h"
#include "../Player.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../data/PixelCanvas.h"
#include "../enemies/Enemy.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <fstream>
#include <limits>
#include <allegro5/allegro.h>

using namespace std;

namespace LevelSetting {
	constexpr char level_path_format[] = "./assets/level/ZONE%d.txt";
	constexpr char tileset_path_format[] = "./assets/image/tile/zone%d.png";
	constexpr int tile_img_size = 16;
	// The order follows EnemyType.
	constexpr char enemy_symbols[] = "1234567NS";
	constexpr int corridor_length = 4;
	constexpr double lamp_radius = 4.5 * Level::TILE;
	constexpr double screen_radius = 3 * Level::TILE;
	constexpr double hold_time = 20;
	constexpr double hold_spawn_period = 4;
	constexpr double collapse_period = 4;
	constexpr double collapse_warn = 1;
	constexpr int collapse_dmg = 2;
	constexpr float default_ambient = 0.25;
	constexpr int path_lookahead = 6;
}

static_assert(LevelSetting::tile_img_size * PixelCanvas::SCALE == Level::TILE, "tile images must fill a tile exactly.");

// Where the images are in a tileset, as {column, row} of 16x16 cells.
namespace TileImage {
	struct Cell { int x, y; };
	constexpr Cell FLOOR{0, 0};      // '.': plain, then 3 details
	constexpr Cell FLOOR_2{4, 0};    // ',': plain, then 3 details
	constexpr Cell WALL{0, 1};
	constexpr Cell WALL_FRONT{1, 1}; // plain, then 3 variants
	constexpr Cell EXIT_SIGN{5, 1};
	constexpr Cell DOOR_OPEN{6, 1};
	constexpr Cell DOOR_LOCKED{7, 1};
	constexpr Cell COVER{0, 2};      // top and front of C, then T, then H
	constexpr Cell WATER{6, 2};
	constexpr Cell SHORE{7, 2};      // water below land
	constexpr Cell DECOR{0, 3};      // a-h
	constexpr Cell OIL{0, 4};
	constexpr Cell SHADOW{1, 4};     // drawn over whatever is below a wall or cover
}

static Point tile_center(int x, int y) {
	return Point{(x + 0.5) * Level::TILE, (y + 0.5) * Level::TILE};
}

static bool is_floor(char c) { return c == '.' || c == ','; }
static bool is_cover(char c) { return c == 'C' || c == 'T' || c == 'H'; }

// Fixed per tile, so details are scattered around but stay put.
static unsigned tile_hash(int x, int y) {
	unsigned h = x * 374761393u + y * 668265263u;
	h = (h ^ (h >> 13)) * 1274126177u;
	return h ^ (h >> 16);
}

Rectangle
Room::interior() const {
	return Rectangle{
		(x + 1) * Level::TILE, (y + 1) * Level::TILE,
		(x + w - 1) * Level::TILE, (y + h - 1) * Level::TILE};
}

Point
Room::clamp(const Point &p, double margin) const {
	Rectangle r = interior();
	return Point{
		std::clamp(p.x, r.x1 + margin, r.x2 - margin),
		std::clamp(p.y, r.y1 + margin, r.y2 - margin)};
}

/* ---------------------------------- loading ---------------------------------- */

namespace {
	struct RoomText {
		string name;
		vector<string> rows;
	};

	// The floor under an object or decoration is the one that most of its neighbours have.
	char floor_around(const RoomText &room, int x, int y) {
		int second = 0, first = 0;
		for(int dy = -1; dy <= 1; ++dy) {
			for(int dx = -1; dx <= 1; ++dx) {
				int nx = x + dx, ny = y + dy;
				if(ny < 0 || ny >= static_cast<int>(room.rows.size()) || nx < 0 || nx >= static_cast<int>(room.rows[ny].size())) continue;
				second += room.rows[ny][nx] == ',';
				first += room.rows[ny][nx] == '.';
			}
		}
		return second > first ? ',' : '.';
	}

	// Returns {first row, number of rows} of the doors in a column.
	pair<int, int> find_doors(const RoomText &room, size_t col) {
		int first = -1, count = 0;
		for(size_t i = 0; i < room.rows.size(); ++i) {
			if(room.rows[i][col] != 'D') continue;
			if(first == -1) first = i;
			++count;
		}
		return {first, count};
	}

	Objective parse_objective(const string &s) {
		if(s == "repair") return Objective::REPAIR;
		if(s == "hold") return Objective::HOLD;
		if(s == "boss") return Objective::BOSS;
		GAME_ASSERT(false, "unknown objective: %s.", s.c_str());
	}

	Hazard parse_hazard(const string &s) {
		if(s == "none") return Hazard::NONE;
		if(s == "collapse") return Hazard::COLLAPSE;
		if(s == "quiet") return Hazard::QUIET;
		if(s == "fog") return Hazard::FOG;
		GAME_ASSERT(false, "unknown hazard: %s.", s.c_str());
	}
}

void
Level::load(int zone) {
	char path[64];
	snprintf(path, sizeof(path), LevelSetting::level_path_format, zone);
	ifstream file(path);
	GAME_ASSERT(file.is_open(), "cannot find level: %s.", path);
	char image_path[64];
	snprintf(image_path, sizeof(image_path), LevelSetting::tileset_path_format, zone);
	tileset = image_path;

	objective = Objective::REPAIR;
	hazard = Hazard::NONE;
	ambient.fill(LevelSetting::default_ambient);
	hold_timer = LevelSetting::hold_time;

	vector<RoomText> texts;
	string line;
	while(getline(file, line)) {
		while(!line.empty() && isspace(static_cast<unsigned char>(line.back()))) line.pop_back();
		if(line.empty() || line.rfind("//", 0) == 0) continue;
		if(line.rfind("objective ", 0) == 0) objective = parse_objective(line.substr(10));
		else if(line.rfind("ambient ", 0) == 0) {
			int r, g, b;
			GAME_ASSERT(sscanf(line.c_str() + 8, "%d %d %d", &r, &g, &b) == 3, "%s: ambient needs 3 numbers.", path);
			ambient = {r / 255.f, g / 255.f, b / 255.f};
		}
		else if(line.rfind("hazard ", 0) == 0) hazard = parse_hazard(line.substr(7));
		else if(line.rfind("story ", 0) == 0) story.push_back(line.substr(6));
		else if(line.rfind("room ", 0) == 0) texts.push_back({line.substr(5), {}});
		else {
			GAME_ASSERT(!texts.empty(), "%s: tiles must come after a room line.", path);
			vector<string> &rows = texts.back().rows;
			GAME_ASSERT(rows.empty() || rows[0].size() == line.size(),
				"%s: row %zu of room \"%s\" has a different width.", path, rows.size() + 1, texts.back().name.c_str());
			rows.push_back(line);
		}
	}
	GAME_ASSERT(!texts.empty(), "%s: no rooms.", path);

	// Place the rooms so that connected doors are on the same row.
	int x = 0, y = 0, top = 0, bottom = 0;
	for(size_t i = 0; i < texts.size(); ++i) {
		const RoomText &text = texts[i];
		GAME_ASSERT(!text.rows.empty(), "%s: room \"%s\" is empty.", path, text.name.c_str());
		if(i > 0) {
			const RoomText &prev = texts[i - 1];
			auto [out_row, out_count] = find_doors(prev, prev.rows[0].size() - 1);
			auto [in_row, in_count] = find_doors(text, 0);
			GAME_ASSERT(out_count > 0 && out_count == in_count,
				"%s: doors between \"%s\" and \"%s\" do not match.", path, prev.name.c_str(), text.name.c_str());
			x += prev.rows[0].size() + LevelSetting::corridor_length;
			y += out_row - in_row;
		}
		Room room;
		room.name = text.name;
		room.x = x, room.y = y;
		room.w = text.rows[0].size(), room.h = text.rows.size();
		rooms.push_back(room);
		top = min(top, y);
		bottom = max(bottom, y + room.h);
	}
	grid.assign(bottom - top, string(rooms.back().x + rooms.back().w, '.'));
	decor.assign(grid.size(), string(grid[0].size(), ' '));
	under = grid;
	for(string &row : grid) fill(row.begin(), row.end(), ' ');

	bool has_start = false;
	for(size_t i = 0; i < rooms.size(); ++i) {
		Room &room = rooms[i];
		room.y -= top;
		for(int ty = 0; ty < room.h; ++ty) {
			for(int tx = 0; tx < room.w; ++tx) {
				char c = texts[i].rows[ty][tx];
				Point p = tile_center(room.x + tx, room.y + ty);
				char &tile = grid[room.y + ty][room.x + tx];
				tile = under[room.y + ty][room.x + tx] = floor_around(texts[i], tx, ty);
				if(strchr("#.,CTH~oD", c)) tile = c;
				else if(c >= 'a' && c <= 'h') decor[room.y + ty][room.x + tx] = c;
				else if(c == 'E') {
					tile = '#';
					decor[room.y + ty][room.x + tx] = c;
					exit_signs.push_back(p.moved(PI / 2, 0.3 * TILE));
				}
				else if(c == 'L') lamps.push_back(make_unique<Lamp>(p, LevelSetting::lamp_radius, false));
				else if(c == 'F') lamps.push_back(make_unique<Lamp>(p, LevelSetting::screen_radius, true));
				else if(c == 'B') breakers.push_back(make_unique<Breaker>(p));
				else if(c == 'P') player_start = p, has_start = true;
				else if(const char *s = strchr(LevelSetting::enemy_symbols, c)) {
					EnemyType type = static_cast<EnemyType>(s - LevelSetting::enemy_symbols);
					room.spawns.emplace_back(type, p);
					if(type == EnemyType::NESSIE) tile = '~';
					if(type != EnemyType::MOTH && type != EnemyType::NESSIE && type != EnemyType::SEGFAULT)
						reinforcements.push_back(type);
				}
				else GAME_ASSERT(false, "%s: unknown tile '%c' in room \"%s\".", path, c, room.name.c_str());
			}
		}
		if(i == 0) continue;
		const Room &prev = rooms[i - 1];
		auto [row, count] = find_doors(texts[i], 0);
		for(int tx = prev.x + prev.w; tx < room.x; ++tx)
			for(int ty = -1; ty <= count; ++ty)
				grid[room.y + row + ty][tx] = (ty == -1 || ty == count) ? '#' : '.';
	}
	GAME_ASSERT(has_start, "%s: no player start.", path);
	GAME_ASSERT(objective == Objective::BOSS || !breakers.empty(), "%s: no breakers to repair.", path);
	debug_log("<Level> load zone %d: %zu rooms.\n", zone, rooms.size());
}

/* ---------------------------------- update ---------------------------------- */

void
Level::update() {
	DataCenter *DC = DataCenter::get_instance();
	const Circle &body = static_cast<const Circle&>(*DC->player->shape);
	for(size_t i = 0; i < rooms.size(); ++i) {
		Room &room = rooms[i];
		Rectangle in = room.interior();
		if(body.overlap(in)) current_room = i;
		// Wait until the whole body is inside, otherwise the player would be stuck in the locked door.
		bool inside = in.x1 <= body.x - body.r && body.x + body.r <= in.x2;
		if(room.state == Room::STATE::IDLE && current_room == i && inside) activate(room);
		if(room.state == Room::STATE::ACTIVE && DC->enemies.empty()) {
			debug_log("<Level> room cleared: %s\n", room.name.c_str());
			room.state = Room::STATE::CLEARED;
		}
	}
	for(auto &lamp : lamps) lamp->update();
	for(auto &breaker : breakers) breaker->update();
	if(objective == Objective::HOLD && all_repaired()) {
		hold_timer -= DC->dt();
		hold_spawn_timer -= DC->dt();
		if(hold_spawn_timer <= 0) {
			hold_spawn_timer = LevelSetting::hold_spawn_period;
			spawn_reinforcement();
		}
	}
	update_hazard();
}

void
Level::activate(Room &room) {
	DataCenter *DC = DataCenter::get_instance();
	debug_log("<Level> enter room: %s\n", room.name.c_str());
	room.state = Room::STATE::ACTIVE;
	DC->player->last_seen = DC->player->center();
	for(auto &[type, p] : room.spawns)
		DC->enemies.push_back(Enemy::create(type, p));
}

void
Level::update_hazard() {
	if(hazard != Hazard::COLLAPSE) return;
	DataCenter *DC = DataCenter::get_instance();
	hazard_timer += DC->dt();
	if(hazard_timer < LevelSetting::collapse_period) return;
	hazard_timer = 0;
	DC->area_attacks.push_back(make_unique<AreaAttack>(
		random_floor(0), 1.5 * TILE, LevelSetting::collapse_warn, LevelSetting::collapse_dmg));
}

void
Level::spawn_reinforcement() {
	if(reinforcements.empty()) return;
	EnemyType type = reinforcements[rand_int(0, reinforcements.size() - 1)];
	DataCenter::get_instance()->enemies.push_back(Enemy::create(type, random_floor(4 * TILE)));
}

void
Level::relight_all() {
	for(auto &lamp : lamps) lamp->relight();
}

bool
Level::all_repaired() const {
	return all_of(breakers.begin(), breakers.end(), [](auto &b) { return b->is_repaired(); });
}

bool
Level::is_complete() const {
	switch(objective) {
		case Objective::REPAIR: return all_repaired();
		case Objective::HOLD: return all_repaired() && hold_timer <= 0;
		case Objective::BOSS: return boss_defeated;
	}
	return false;
}

string
Level::objective_text() const {
	if(objective == Objective::BOSS) return "擊敗 Boss";
	if(objective == Objective::HOLD && all_repaired())
		return "撐過 " + to_string(static_cast<int>(ceil(max(0.0, hold_timer)))) + " 秒";
	int done = count_if(breakers.begin(), breakers.end(), [](auto &b) { return b->is_repaired(); });
	return "修復配電箱 " + to_string(done) + "/" + to_string(breakers.size());
}

string
Level::goal_text() const {
	if(objective == Objective::BOSS) return "擊敗 Boss";
	string goal = "修復 " + to_string(breakers.size()) + " 個配電箱";
	if(objective == Objective::HOLD)
		goal += "，再撐過 " + to_string(static_cast<int>(LevelSetting::hold_time)) + " 秒";
	return goal;
}

/* ---------------------------------- terrain ---------------------------------- */

char
Level::tile_at(int x, int y) const {
	if(y < 0 || y >= static_cast<int>(grid.size())) return ' ';
	if(x < 0 || x >= static_cast<int>(grid[y].size())) return ' ';
	return grid[y][x];
}

bool
Level::is_locked() const {
	return any_of(rooms.begin(), rooms.end(), [](const Room &r) { return r.state == Room::STATE::ACTIVE; });
}

bool
Level::blocks_light(int x, int y) const {
	char c = tile_at(x, y);
	return c == ' ' || c == '#' || is_cover(c) || (c == 'D' && is_locked());
}

bool
Level::blocks_move(int x, int y, bool flying) const {
	char c = tile_at(x, y);
	if(flying && (is_cover(c) || c == '~')) return false;
	return c == '~' || blocks_light(x, y);
}

bool
Level::blocks_bullet(const Point &p) const {
	return blocks_light(floor(p.x / TILE), floor(p.y / TILE));
}

bool
Level::is_oil(const Point &p) const {
	return tile_at(floor(p.x / TILE), floor(p.y / TILE)) == 'o';
}

bool
Level::collides(const Shape &s, bool flying) const {
	int cx = floor(s.center_x() / TILE), cy = floor(s.center_y() / TILE);
	for(int y = cy - 2; y <= cy + 2; ++y)
		for(int x = cx - 2; x <= cx + 2; ++x)
			if(blocks_move(x, y, flying) && s.overlap(Rectangle{x * TILE, y * TILE, (x + 1) * TILE, (y + 1) * TILE}))
				return true;
	return false;
}

void
Level::move(Object &obj, double dx, double dy, bool flying) const {
	// Small steps keep fast movement (dash, charge) from tunnelling through walls.
	int steps = max(1.0, ceil(max(abs(dx), abs(dy)) / (TILE / 8)));
	for(int i = 0; i < steps; ++i) {
		Point old = obj.center();
		obj.shape->update_center_x(old.x + dx / steps);
		if(collides(*obj.shape, flying)) obj.shape->update_center_x(old.x);
		obj.shape->update_center_y(old.y + dy / steps);
		if(collides(*obj.shape, flying)) obj.shape->update_center_y(old.y);
	}
}

// Grid traversal (DDA): visits exactly the tiles that the ray passes through.
double
Level::cast_ray(const Point &from, double angle, double max_dist, double wall_depth) const {
	constexpr double INF = numeric_limits<double>::infinity();
	double dx = cos(angle), dy = sin(angle);
	int x = floor(from.x / TILE), y = floor(from.y / TILE);
	int step_x = dx > 0 ? 1 : -1, step_y = dy > 0 ? 1 : -1;
	double delta_x = dx == 0 ? INF : TILE / abs(dx);
	double delta_y = dy == 0 ? INF : TILE / abs(dy);
	double next_x = dx == 0 ? INF : ((dx > 0 ? (x + 1) * TILE - from.x : from.x - x * TILE) / abs(dx));
	double next_y = dy == 0 ? INF : ((dy > 0 ? (y + 1) * TILE - from.y : from.y - y * TILE) / abs(dy));
	bool inside = false;
	while(true) {
		double dist;
		bool hit_side = next_x < next_y;
		if(hit_side) dist = next_x, next_x += delta_x, x += step_x;
		else dist = next_y, next_y += delta_y, y += step_y;
		if(dist >= max_dist) return max_dist;
		bool blocked = blocks_light(x, y);
		if(inside && (!blocked || tile_at(x, y) == ' ')) return dist;
		if(inside || !blocked) continue;
		if(wall_depth == 0) return dist;
		inside = true;
		// Measured straight into the surface, so the lit edge stays parallel to the wall.
		max_dist = min(max_dist, dist + wall_depth / abs(hit_side ? dx : dy));
	}
}

bool
Level::clear_line(const Point &from, const Point &to, double radius, bool flying) const {
	double dist = Point::dist(from, to), angle = Point::angle(from, to);
	int steps = max(1.0, ceil(dist / (TILE / 4)));
	// The middle and both sides of the body.
	for(double side : {0.0, -radius, radius}) {
		Point start = from.moved(angle + PI / 2, side);
		for(int i = 0; i <= steps; ++i) {
			Point p = start.moved(angle, dist * i / steps);
			if(blocks_move(floor(p.x / TILE), floor(p.y / TILE), flying)) return false;
		}
	}
	return true;
}

const Room *
Level::room_at(int x, int y) const {
	for(const Room &r : rooms)
		if(r.x <= x && x < r.x + r.w && r.y <= y && y < r.y + r.h) return &r;
	return nullptr;
}

Point
Level::next_waypoint(const Point &from, const Point &to, double radius, bool flying) const {
	if(clear_line(from, to, radius, flying)) return to;
	int fx = floor(from.x / TILE), fy = floor(from.y / TILE);
	const Room *r = room_at(fx, fy);
	if(!r) return to;
	int tx = clamp(static_cast<int>(floor(to.x / TILE)), r->x, r->x + r->w - 1);
	int ty = clamp(static_cast<int>(floor(to.y / TILE)), r->y, r->y + r->h - 1);
	auto id = [r](int x, int y) { return (y - r->y) * r->w + (x - r->x); };
	auto inside = [r](int x, int y) { return r->x <= x && x < r->x + r->w && r->y <= y && y < r->y + r->h; };
	// Diagonal steps may not cut the corner of a wall.
	auto can_step = [&](int x, int y, int dx, int dy) {
		if(!inside(x + dx, y + dy) || blocks_move(x + dx, y + dy, flying)) return false;
		return !(dx && dy) || (!blocks_move(x + dx, y, flying) && !blocks_move(x, y + dy, flying));
	};
	constexpr int dirs[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

	// Distances to the target, searched outward from it.
	vector<int> dist(r->w * r->h, -1);
	deque<pair<int, int>> queue{{tx, ty}};
	dist[id(tx, ty)] = 0;
	while(!queue.empty() && dist[id(fx, fy)] == -1) {
		auto [x, y] = queue.front();
		queue.pop_front();
		for(auto [dx, dy] : dirs) {
			if(!can_step(x, y, dx, dy) || dist[id(x + dx, y + dy)] != -1) continue;
			dist[id(x + dx, y + dy)] = dist[id(x, y)] + 1;
			queue.push_back({x + dx, y + dy});
		}
	}
	if(dist[id(fx, fy)] == -1) return to;

	// Follow the path and aim at the farthest tile on it that can be reached in a straight line.
	Point aim = to;
	int x = fx, y = fy;
	for(int i = 0; i < LevelSetting::path_lookahead && dist[id(x, y)] > 0; ++i) {
		for(auto [dx, dy] : dirs) {
			if(!can_step(x, y, dx, dy) || dist[id(x + dx, y + dy)] != dist[id(x, y)] - 1) continue;
			x += dx, y += dy;
			break;
		}
		Point p = dist[id(x, y)] == 0 ? to : tile_center(x, y);
		if(i > 0 && !clear_line(from, p, radius, flying)) break;
		aim = p;
	}
	return aim;
}

vector<Point>
Level::shore_tiles() const {
	vector<Point> res;
	const Room &r = room();
	for(int y = r.y; y < r.y + r.h; ++y)
		for(int x = r.x; x < r.x + r.w; ++x)
			if(tile_at(x, y) == '~' && (is_floor(tile_at(x - 1, y)) || is_floor(tile_at(x + 1, y))
				|| is_floor(tile_at(x, y - 1)) || is_floor(tile_at(x, y + 1))))
				res.push_back(tile_center(x, y));
	return res;
}

Point
Level::random_floor(double min_dist) const {
	const Room &r = room();
	Point player = DataCenter::get_instance()->player->center();
	vector<Point> all, far;
	for(int y = r.y; y < r.y + r.h; ++y) {
		for(int x = r.x; x < r.x + r.w; ++x) {
			if(!is_floor(tile_at(x, y))) continue;
			Point p = tile_center(x, y);
			all.push_back(p);
			if(Point::dist(p, player) >= min_dist) far.push_back(p);
		}
	}
	const vector<Point> &pool = far.empty() ? all : far;
	GAME_ASSERT(!pool.empty(), "room \"%s\" has no floor.", r.name.c_str());
	return pool[rand_int(0, pool.size() - 1)];
}

/* ---------------------------------- draw ---------------------------------- */

void
Level::draw() const {
	using namespace TileImage;
	DataCenter *DC = DataCenter::get_instance();
	int left = floor(DC->camera.x / TILE), right = floor((DC->camera.x + DC->window_width) / TILE);
	int top = floor(DC->camera.y / TILE), bottom = floor((DC->camera.y + DC->window_height) / TILE);
	bool locked = is_locked();
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(tileset);
	constexpr int size = LevelSetting::tile_img_size;
	auto draw_cell = [&](Cell cell, int x, int y) {
		al_draw_scaled_bitmap(image, cell.x * size, cell.y * size, size, size, x * TILE, y * TILE, TILE, TILE, 0);
	};
	al_hold_bitmap_drawing(true);
	for(int y = top; y <= bottom; ++y) {
		for(int x = left; x <= right; ++x) {
			char c = tile_at(x, y), below = tile_at(x, y + 1), above = tile_at(x, y - 1);
			if(c == ' ') continue;
			unsigned hash = tile_hash(x, y);
			// Floors have a few details; walls show a variant on 3 in 10 tiles.
			int detail = hash % 16 < 3 ? hash % 16 + 1 : 0;
			int variant = hash % 10 < 3 ? hash % 10 + 1 : 0;
			char floor = is_floor(c) ? c : under[y][x];
			Cell cell = floor == ',' ? Cell{FLOOR_2.x + detail, FLOOR_2.y} : Cell{FLOOR.x + detail, FLOOR.y};
			// Covers can have see-through parts.
			if(is_cover(c)) draw_cell(cell, x, y);
			// Walls and covers show their front face when nothing of the same kind is below them.
			if(c == '#' && below == '#') cell = WALL;
			else if(c == '#') cell = decor[y][x] == 'E' ? EXIT_SIGN : Cell{WALL_FRONT.x + variant, WALL_FRONT.y};
			else if(is_cover(c)) cell = Cell{COVER.x + 2 * static_cast<int>(strchr("CTH", c) - "CTH") + (below != c), COVER.y};
			else if(c == '~') cell = above == '~' || above == ' ' ? WATER : SHORE;
			else if(c == 'o') cell = OIL;
			else if(c == 'D') cell = locked ? DOOR_LOCKED : DOOR_OPEN;
			draw_cell(cell, x, y);
			if(decor[y][x] >= 'a' && decor[y][x] <= 'h') draw_cell(Cell{DECOR.x + decor[y][x] - 'a', DECOR.y}, x, y);
			if(c != '#' && !is_cover(c) && (above == '#' || is_cover(above))) draw_cell(SHADOW, x, y);
		}
	}
	al_hold_bitmap_drawing(false);
}
