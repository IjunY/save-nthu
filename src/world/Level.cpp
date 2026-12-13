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
}

static_assert(LevelSetting::tile_img_size * PixelCanvas::SCALE == Level::TILE, "tile images must fill a tile exactly.");

// The order of the images in a tileset.
enum TileImage {
	FLOOR, FLOOR_DETAIL, WALL, WALL_FRONT, COVER, COVER_FRONT, WATER, OIL, DOOR_OPEN, DOOR_LOCKED
};

static Point tile_center(int x, int y) {
	return Point{(x + 0.5) * Level::TILE, (y + 0.5) * Level::TILE};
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
	hold_timer = LevelSetting::hold_time;

	vector<RoomText> texts;
	string line;
	while(getline(file, line)) {
		while(!line.empty() && isspace(static_cast<unsigned char>(line.back()))) line.pop_back();
		if(line.empty()) continue;
		if(line.rfind("objective ", 0) == 0) objective = parse_objective(line.substr(10));
		else if(line.rfind("hazard ", 0) == 0) hazard = parse_hazard(line.substr(7));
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
	grid.assign(bottom - top, string(rooms.back().x + rooms.back().w, ' '));

	bool has_start = false;
	for(size_t i = 0; i < rooms.size(); ++i) {
		Room &room = rooms[i];
		room.y -= top;
		for(int ty = 0; ty < room.h; ++ty) {
			for(int tx = 0; tx < room.w; ++tx) {
				char c = texts[i].rows[ty][tx];
				Point p = tile_center(room.x + tx, room.y + ty);
				char &tile = grid[room.y + ty][room.x + tx];
				tile = '.';
				if(strchr("#.C~oD", c)) tile = c;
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
	if(objective == Objective::BOSS) return "Defeat the boss";
	if(objective == Objective::HOLD && all_repaired())
		return "Survive " + to_string(static_cast<int>(ceil(max(0.0, hold_timer)))) + "s";
	int done = count_if(breakers.begin(), breakers.end(), [](auto &b) { return b->is_repaired(); });
	return "Repair breakers " + to_string(done) + "/" + to_string(breakers.size());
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
	return c == ' ' || c == '#' || c == 'C' || (c == 'D' && is_locked());
}

bool
Level::blocks_move(int x, int y, bool flying) const {
	char c = tile_at(x, y);
	if(flying && (c == 'C' || c == '~')) return false;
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

vector<Point>
Level::shore_tiles() const {
	vector<Point> res;
	const Room &r = room();
	for(int y = r.y; y < r.y + r.h; ++y)
		for(int x = r.x; x < r.x + r.w; ++x)
			if(tile_at(x, y) == '~' && (tile_at(x - 1, y) == '.' || tile_at(x + 1, y) == '.'
				|| tile_at(x, y - 1) == '.' || tile_at(x, y + 1) == '.'))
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
			if(tile_at(x, y) != '.') continue;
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
	DataCenter *DC = DataCenter::get_instance();
	int left = floor(DC->camera.x / TILE), right = floor((DC->camera.x + DC->window_width) / TILE);
	int top = floor(DC->camera.y / TILE), bottom = floor((DC->camera.y + DC->window_height) / TILE);
	bool locked = is_locked();
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(tileset);
	constexpr int size = LevelSetting::tile_img_size;
	al_hold_bitmap_drawing(true);
	for(int y = top; y <= bottom; ++y) {
		for(int x = left; x <= right; ++x) {
			char c = tile_at(x, y);
			if(c == ' ') continue;
			// Walls and covers show their front face when nothing of the same kind is below them.
			bool front = tile_at(x, y + 1) != c;
			TileImage tile = (x * 7 + y * 13) % 11 == 0 ? FLOOR_DETAIL : FLOOR;
			if(c == '#') tile = front ? WALL_FRONT : WALL;
			else if(c == 'C') tile = front ? COVER_FRONT : COVER;
			else if(c == '~') tile = WATER;
			else if(c == 'o') tile = OIL;
			else if(c == 'D') tile = locked ? DOOR_LOCKED : DOOR_OPEN;
			al_draw_scaled_bitmap(image, tile * size, 0, size, size, x * TILE, y * TILE, TILE, TILE, 0);
		}
	}
	al_hold_bitmap_drawing(false);
}
