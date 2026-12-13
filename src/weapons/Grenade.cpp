#include "Grenade.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../shapes/Circle.h"
#include "../world/Level.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace GrenadeSetting {
	constexpr double speed = 10 * Level::TILE;
	constexpr double max_throw = 7 * Level::TILE;
	constexpr double effect_radius = 5 * Level::TILE;
	constexpr double effect_time = 8;
}

Grenade::Grenade(const Point &from, const Point &target) {
	shape.reset(new Circle{from.x, from.y, 8});
	angle = Point::angle(from, target);
	double wanted = std::min(Point::dist(from, target), GrenadeSetting::max_throw);
	fly_dist = DataCenter::get_instance()->level->cast_ray(from, angle, wanted);
}

void
Grenade::update() {
	DataCenter *DC = DataCenter::get_instance();
	double step = std::min(fly_dist, GrenadeSetting::speed * DC->dt());
	set_center(center().moved(angle, step));
	fly_dist -= step;
	if(fly_dist > 0) return;
	for(auto &lamp : DC->level->lamps)
		if(Point::dist(lamp->center(), center()) <= GrenadeSetting::effect_radius)
			lamp->extinguish(GrenadeSetting::effect_time);
	alive = false;
}

void
Grenade::draw() {
	constexpr int S = PixelCanvas::SCALE;
	Point p = PixelCanvas::snap(center());
	al_draw_filled_rectangle(p.x - 2 * S, p.y - 2 * S, p.x + 2 * S, p.y + 2 * S, al_map_rgb(38, 43, 68));
	al_draw_filled_rectangle(p.x - S, p.y - S, p.x + S, p.y + S, al_map_rgb(44, 232, 245));
}
