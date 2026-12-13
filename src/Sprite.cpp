#include "Sprite.h"
#include "data/ImageCenter.h"
#include "data/PixelCanvas.h"
#include <cmath>
#include <allegro5/allegro.h>

namespace SpriteSetting {
	constexpr double frames_per_second = 7;
	constexpr double min_movement = 0.05;
}

void
Sprite::track(const Point &pos, double dt) {
	bool moving = tracked && Point::dist(pos, last_pos) > SpriteSetting::min_movement;
	if(moving) face(Point::angle(last_pos, pos));
	if(moving || hovers) time += dt;
	else time = 0;
	last_pos = pos;
	tracked = true;
}

void
Sprite::face(double angle) {
	double dx = std::cos(angle), dy = std::sin(angle);
	if(std::abs(dx) > std::abs(dy)) row = dx > 0 ? RIGHT : LEFT;
	else row = dy > 0 ? DOWN : UP;
}

void
Sprite::draw(const Point &center, double hitbox_radius, ALLEGRO_COLOR tint) const {
	ALLEGRO_BITMAP *sheet = ImageCenter::get_instance()->get(path);
	int size = al_get_bitmap_height(sheet) / ROW_MAX;
	int frames = al_get_bitmap_width(sheet) / size;
	int frame = static_cast<int>(time * SpriteSetting::frames_per_second) % frames;
	double w = size * PixelCanvas::SCALE;
	Point p = PixelCanvas::snap(center);
	al_draw_tinted_scaled_bitmap(sheet, tint, frame * size, row * size, size, size,
		p.x - PixelCanvas::snap(w / 2), p.y + PixelCanvas::snap(hitbox_radius) - w, w, w, 0);
}

void
Sprite::draw_cell(const std::string &path, int cell, const Point &center, int scale) {
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(path);
	int size = al_get_bitmap_height(image);
	double w = size * scale;
	Point p = PixelCanvas::snap(Point{center.x - w / 2, center.y - w / 2});
	al_draw_scaled_bitmap(image, cell * size, 0, size, size, p.x, p.y, w, w, 0);
}
