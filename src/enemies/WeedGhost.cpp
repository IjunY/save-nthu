#include "WeedGhost.h"
#include "../Utils.h"
#include "../world/Level.h"

namespace WeedGhostSetting {
	constexpr double burst_period = 2.5;
	constexpr int burst_leaves = 3;
	constexpr double leaf_period = 0.15;
	constexpr double bullet_speed = 6;
	constexpr int dmg = 2;
	constexpr double keep_dist = 4 * Level::TILE;
}

WeedGhost::WeedGhost(const Point &p) : Enemy{p, {"weed_ghost", true, 30, 1.5, 18}} {
	hears_everywhere = true;
	burst_timer = rand_real(1, WeedGhostSetting::burst_period);
}

void
WeedGhost::move() {
	if(Point::dist(center(), known_position()) > WeedGhostSetting::keep_dist) walk_to(known_position(), stats.speed);
}

void
WeedGhost::attack() {
	using namespace WeedGhostSetting;
	if(tick(burst_timer, burst_period)) leaves_left = burst_leaves;
	if(leaves_left > 0 && tick(leaf_timer, leaf_period)) {
		--leaves_left;
		shoot(Point::angle(center(), aim_position()), bullet_speed, dmg);
	}
}
