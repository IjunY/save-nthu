#include "LaserPointer.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../enemies/Enemy.h"
#include "../shapes/Circle.h"
#include "../world/Level.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace LaserPointerSetting {
	constexpr double energy_per_second = 20;
	constexpr double dmg_per_second = 40;
	constexpr double range = 16 * Level::TILE;
	constexpr double half_width = 4;
}

// Fires every frame, so the cost and damage are scaled by the frame time.
LaserPointer::LaserPointer() : Weapon{{
	"Laser Pointer", 0, 100, LaserPointerSetting::energy_per_second * DataCenter::get_instance()->dt(),
	3 * Level::TILE, false}} {}

void
LaserPointer::update(const Point &from, const Point &target, bool trigger) {
	firing = false;
	Weapon::update(from, target, trigger);
}

static double dist_to_segment(const Point &p, const Point &a, const Point &b) {
	double len2 = Point::dist2(a, b);
	if(len2 == 0) return Point::dist(p, a);
	double t = ((p.x - a.x) * (b.x - a.x) + (p.y - a.y) * (b.y - a.y)) / len2;
	t = std::clamp(t, 0.0, 1.0);
	return Point::dist(p, Point{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t});
}

void
LaserPointer::fire(const Point &from, double angle) {
	using namespace LaserPointerSetting;
	DataCenter *DC = DataCenter::get_instance();
	firing = true;
	beam_start = from;
	beam_end = from.moved(angle, DC->level->cast_ray(from, angle, range));
	auto touches = [this](const Object &obj) {
		double r = static_cast<const Circle&>(*obj.shape).r;
		return dist_to_segment(obj.center(), beam_start, beam_end) <= r + half_width;
	};
	for(auto &enemy : DC->enemies)
		if(enemy->alive && enemy->is_hittable() && touches(*enemy))
			enemy->take_damage(dmg_per_second * DC->dt());
	for(auto &lamp : DC->level->lamps)
		if(lamp->is_on() && touches(*lamp)) lamp->extinguish();
}

void
LaserPointer::draw() const {
	if(!firing) return;
	al_draw_line(beam_start.x, beam_start.y, beam_end.x, beam_end.y, al_premul_rgba(255, 60, 60, 90), 3 * PixelCanvas::SCALE);
	al_draw_line(beam_start.x, beam_start.y, beam_end.x, beam_end.y, al_map_rgb(255, 170, 170), PixelCanvas::SCALE);
}
