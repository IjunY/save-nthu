#include "DeadlineGhost.h"
#include "../Utils.h"
#include "../world/Level.h"

namespace DeadlineGhostSetting {
	constexpr double ring_period = 3;
	constexpr int ring_bullets = 8;
	constexpr double bullet_speed = 4;
	constexpr int dmg = 2;
	constexpr double orbit_dist = 5 * Level::TILE;
}

DeadlineGhost::DeadlineGhost(const Point &p) : Enemy{p, {"deadline_ghost", true, 40, 2, 20}} {
	ring_timer = DeadlineGhostSetting::ring_period;
	orbit_dir = rand_int(0, 1) ? 1 : -1;
}

void
DeadlineGhost::move() {
	// Walking towards a point slightly ahead on the circle both orbits and corrects the distance.
	Point target = known_position();
	double angle = Point::angle(target, center()) + orbit_dir * 0.35;
	Point before = center();
	walk_to(target.moved(angle, DeadlineGhostSetting::orbit_dist), stats.speed);
	if(Point::dist(before, center()) < 0.1) orbit_dir = -orbit_dir;
}

void
DeadlineGhost::attack() {
	using namespace DeadlineGhostSetting;
	if(tick(ring_timer, ring_period)) shoot_ring(ring_bullets, bullet_speed, dmg, rand_real(0, PI / 4));
}
