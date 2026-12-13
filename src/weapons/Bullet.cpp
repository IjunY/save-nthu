#include "Bullet.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../shapes/Circle.h"
#include "../world/Level.h"
#include <cmath>
#include <allegro5/allegro_primitives.h>

namespace BulletSetting {
	constexpr double radius = 5;
}

Bullet::Bullet(const Point &p, double angle, double speed, double fly_dist, int dmg, bool from_player, ALLEGRO_COLOR color) :
	dmg{dmg}, from_player{from_player},
	vx{std::cos(angle) * speed}, vy{std::sin(angle) * speed},
	fly_dist{fly_dist}, color{color}
{
	shape.reset(new Circle{p.x, p.y, BulletSetting::radius});
}

void
Bullet::update() {
	DataCenter *DC = DataCenter::get_instance();
	double dx = vx * DC->dt(), dy = vy * DC->dt();
	Point p = center();
	set_center(Point{p.x + dx, p.y + dy});
	fly_dist -= std::hypot(dx, dy);
	if(fly_dist <= 0 || DC->level->blocks_bullet(center())) alive = false;
}

void
Bullet::draw() {
	constexpr int S = PixelCanvas::SCALE;
	Point p = PixelCanvas::snap(center());
	// 3x3 art pixels with a bright one in the middle
	al_draw_filled_rectangle(p.x - S, p.y - S, p.x + 2 * S, p.y + 2 * S, color);
	al_draw_filled_rectangle(p.x, p.y, p.x + S, p.y + S, al_map_rgb(255, 255, 255));
}
