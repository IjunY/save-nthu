#include "Moth.h"
#include "../data/DataCenter.h"
#include "../world/Lamp.h"
#include "../world/Level.h"

namespace MothSetting {
	constexpr double wander_period = 1.5;
}

Moth::Moth(const Point &p) : Enemy{p, {"moth", true, 10, 3, 11}}, wander_target{p} {}

void
Moth::move() {
	DataCenter *DC = DataCenter::get_instance();
	Lamp *nearest = nullptr;
	for(auto &lamp : DC->level->lamps) {
		// Lamps in other rooms are behind locked doors.
		if(!lamp->needs_relight() || !lamp->shape->overlap(DC->level->room().interior())) continue;
		if(!nearest || Point::dist(center(), lamp->center()) < Point::dist(center(), nearest->center()))
			nearest = lamp.get();
	}
	if(nearest) {
		walk_to(nearest->center(), stats.speed, true);
		if(shape->overlap(*nearest->shape)) nearest->relight();
		return;
	}
	if(tick(wander_timer, MothSetting::wander_period)) wander_target = DC->level->random_floor(0);
	walk_to(wander_target, stats.speed / 2, true);
}

void
Moth::attack() {}
