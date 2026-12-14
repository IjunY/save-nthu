#include "Enemy.h"
#include "BikeCouple.h"
#include "CafeteriaLady.h"
#include "DeadlineGhost.h"
#include "Moth.h"
#include "NessieBoss.h"
#include "SegfaultBoss.h"
#include "TA.h"
#include "WeedGhost.h"
#include "ZombieStudent.h"
#include "../Player.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../weapons/Bullet.h"
#include "../world/Level.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace EnemySetting {
	constexpr double noise_time = 3;
	constexpr double blind_spread = 2 * Level::TILE;
	constexpr double bullet_range = 14 * Level::TILE;
}

std::unique_ptr<Enemy>
Enemy::create(EnemyType type, const Point &p) {
	switch(type) {
		case EnemyType::TA: return std::make_unique<TA>(p);
		case EnemyType::DEADLINE_GHOST: return std::make_unique<DeadlineGhost>(p);
		case EnemyType::MOTH: return std::make_unique<Moth>(p);
		case EnemyType::WEED_GHOST: return std::make_unique<WeedGhost>(p);
		case EnemyType::CAFETERIA_LADY: return std::make_unique<CafeteriaLady>(p);
		case EnemyType::BIKE_COUPLE: return std::make_unique<BikeCouple>(p);
		case EnemyType::ZOMBIE_STUDENT: return std::make_unique<ZombieStudent>(p);
		case EnemyType::NESSIE: return std::make_unique<NessieBoss>(p);
		case EnemyType::SEGFAULT: return std::make_unique<SegfaultBoss>(p);
	}
	GAME_ASSERT(false, "enemy type error.");
}

std::string
Enemy::sprite_path(const std::string &name) {
	return "./assets/image/character/" + name + ".png";
}

Enemy::Enemy(const Point &p, const Stats &stats) : stats{stats}, HP{stats.HP}, sprite{sprite_path(stats.sprite), stats.hovers} {
	shape.reset(new Circle{p.x, p.y, stats.radius});
}

void
Enemy::update() {
	if(noise_timer > 0) {
		noise_timer -= DataCenter::get_instance()->dt();
		walk_to(noise, stats.speed);
		if(Point::dist(center(), noise) < Level::TILE) noise_timer = 0;
	} else move();
	attack();
}

void
Enemy::animate() {
	sprite.track(center(), DataCenter::get_instance()->dt());
}

void
Enemy::take_damage(double dmg) {
	HP -= dmg;
	if(HP <= 0) alive = false;
}

void
Enemy::hear(const Point &source) {
	if(!hears_everywhere && DataCenter::get_instance()->level->hazard != Hazard::QUIET) return;
	noise = source;
	noise_timer = EnemySetting::noise_time;
}

Point
Enemy::known_position() const {
	Player *player = DataCenter::get_instance()->player.get();
	return player->is_hidden() ? player->last_seen : player->center();
}

Point
Enemy::aim_position() const {
	Point p = known_position();
	if(!DataCenter::get_instance()->player->is_hidden()) return p;
	return p.moved(rand_real(0, 2 * PI), rand_real(0, EnemySetting::blind_spread));
}

void
Enemy::walk_to(const Point &target, double speed, bool flying) {
	DataCenter *DC = DataCenter::get_instance();
	Point next = DC->level->next_waypoint(center(), target, stats.radius, flying);
	double step = std::min(speed * Level::TILE * DC->dt(), Point::dist(center(), next));
	Point d = Point{}.moved(Point::angle(center(), next), step);
	DC->level->move(*this, d.x, d.y, flying);
}

void
Enemy::walk_straight(double angle, double speed) {
	DataCenter *DC = DataCenter::get_instance();
	Point d = Point{}.moved(angle, speed * Level::TILE * DC->dt());
	DC->level->move(*this, d.x, d.y);
}

void
Enemy::shoot(double angle, double speed, int dmg) {
	// Start at the edge of the body: bosses hover over covers, which would swallow a bullet fired from the center.
	DataCenter::get_instance()->bullets.push_back(std::make_unique<Bullet>(
		center().moved(angle, stats.radius), angle, speed * Level::TILE, EnemySetting::bullet_range, dmg, false, al_map_rgb(255, 120, 90)));
}

void
Enemy::shoot_ring(int count, double speed, int dmg, double offset) {
	for(int i = 0; i < count; ++i)
		shoot(offset + 2 * PI * i / count, speed, dmg);
}

bool
Enemy::touches_player() const {
	return shape->overlap(*DataCenter::get_instance()->player->shape);
}

bool
Enemy::tick(double &timer, double period) const {
	timer -= DataCenter::get_instance()->dt();
	if(timer > 0) return false;
	timer = period;
	return true;
}

void
Enemy::draw() {
	sprite.draw(center(), stats.radius, al_map_rgb(255, 255, 255));
	if(is_boss() || HP >= stats.HP) return;
	constexpr int S = PixelCanvas::SCALE, width = 12 * S;
	Point p = PixelCanvas::snap(Point{center().x - width / 2, center().y + stats.radius + S});
	al_draw_filled_rectangle(p.x, p.y, p.x + width, p.y + 2 * S, al_map_rgb(24, 20, 37));
	al_draw_filled_rectangle(p.x, p.y, p.x + PixelCanvas::snap(width * HP / stats.HP), p.y + 2 * S, al_map_rgb(228, 59, 68));
}
