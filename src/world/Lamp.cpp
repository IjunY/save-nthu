#include "Lamp.h"
#include "../Sprite.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/PixelCanvas.h"
#include "../shapes/Circle.h"
#include <allegro5/allegro.h>

namespace LampSetting {
	// One row per zone, since every place has its own kind of lamp.
	constexpr char lamp_img_path[] = "./assets/image/object/lamp.png";
	constexpr char screen_img_path[] = "./assets/image/object/screen.png";
	constexpr double flame_period = 0.2;
}

// The order of the images in both files.
enum LampImage {
	OFF, BURNING_1, BURNING_2, RESTORED
};

Lamp::Lamp(const Point &p, double radius, bool flickering) : radius{radius}, flickering{flickering} {
	shape.reset(new Circle{p.x, p.y, 14});
}

void
Lamp::update() {
	double dt = DataCenter::get_instance()->dt();
	time += dt;
	if(force_timer > 0) force_timer -= dt;
	if(off_timer > 0) {
		off_timer -= dt;
		if(off_timer <= 0) relight();
	}
	if(flickering) {
		flicker_timer -= dt;
		if(flicker_timer <= 0) {
			flicker_off = !flicker_off;
			flicker_timer = flicker_off ? rand_real(0.5, 1.5) : rand_real(1.5, 3);
		}
	}
}

void
Lamp::extinguish(double seconds) {
	// A lamp that is already off keeps its state, so a grenade never turns a broken lamp back on.
	if(restored || force_timer > 0 || !lit) return;
	lit = false;
	off_timer = seconds;
}

void
Lamp::relight() {
	lit = true;
	off_timer = 0;
}

ALLEGRO_COLOR
Lamp::color() const {
	if(restored) return al_map_rgb(255, 236, 200);
	if(flickering) return al_map_rgb(130, 220, 230);
	return al_map_rgb(140, 60, 255);
}

void
Lamp::draw() {
	LampImage image = OFF;
	if(restored) image = RESTORED;
	else if(is_on()) image = static_cast<int>(time / LampSetting::flame_period) % 2 ? BURNING_2 : BURNING_1;
	if(flickering) Sprite::draw_cell(LampSetting::screen_img_path, image, center(), PixelCanvas::SCALE);
	else Sprite::draw_cell(LampSetting::lamp_img_path, image, center(), PixelCanvas::SCALE, DataCenter::get_instance()->zone - 1);
}
