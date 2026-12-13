#include "OilPuddle.h"
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace OilPuddleSetting {
	constexpr double life = 8;
	constexpr double radius = 20;
}

OilPuddle::OilPuddle(const Point &p) : life{OilPuddleSetting::life} {
	shape.reset(new Circle{p.x, p.y, OilPuddleSetting::radius});
}

void
OilPuddle::update() {
	life -= DataCenter::get_instance()->dt();
	if(life <= 0) alive = false;
}

void
OilPuddle::draw() {
	const Circle &c = static_cast<const Circle&>(*shape);
	al_draw_filled_circle(c.x, c.y, c.r, al_premul_rgba(190, 160, 40, 160 * std::clamp(life, 0.0, 1.0)));
}
