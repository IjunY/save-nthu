#include "AreaAttack.h"
#include "../Player.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../shapes/Circle.h"
#include <cmath>
#include <allegro5/allegro_primitives.h>

namespace AreaAttackSetting {
	constexpr double impact_time = 0.2;
}

AreaAttack::AreaAttack(const Point &p, double radius, double warn_time, int dmg) : timer{warn_time}, dmg{dmg} {
	shape.reset(new Circle{p.x, p.y, radius});
}

void
AreaAttack::update() {
	DataCenter *DC = DataCenter::get_instance();
	timer -= DC->dt();
	if(timer > 0) return;
	if(landed) {
		alive = false;
		return;
	}
	landed = true;
	timer = AreaAttackSetting::impact_time;
	if(shape->overlap(*DC->player->shape)) DC->player->hurt(dmg);
}

void
AreaAttack::draw() {
	const Circle &c = static_cast<const Circle&>(*shape);
	int alpha = landed ? 170 : 50 + 30 * std::sin(timer * 25);
	al_draw_filled_circle(c.x, c.y, c.r, al_premul_rgba(255, 70, 50, alpha));
	al_draw_circle(c.x, c.y, c.r, al_map_rgb(255, 90, 70), PixelCanvas::SCALE);
}
