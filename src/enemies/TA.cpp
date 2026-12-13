#include "TA.h"
#include "../Utils.h"
#include "../world/Level.h"

namespace TASetting {
	constexpr double shoot_period = 1.5;
	constexpr double bullet_speed = 6;
	constexpr int dmg = 1;
	constexpr double keep_dist = 3 * Level::TILE;
}

TA::TA(const Point &p) : Enemy{p, {"ta", false, 20, 2.2, 16}} {
	shoot_timer = rand_real(0.5, TASetting::shoot_period);
}

void
TA::move() {
	if(Point::dist(center(), known_position()) > TASetting::keep_dist) walk_to(known_position(), stats.speed);
}

void
TA::attack() {
	if(tick(shoot_timer, TASetting::shoot_period))
		shoot(Point::angle(center(), aim_position()), TASetting::bullet_speed, TASetting::dmg);
}
