#include "PixelCanvas.h"
#include "DataCenter.h"
#include "../Utils.h"

ALLEGRO_BITMAP*
PixelCanvas::create_layer() const {
	DataCenter *DC = DataCenter::get_instance();
	// Rounded up so that the enlarged canvas always covers the whole window.
	ALLEGRO_BITMAP *layer = al_create_bitmap(
		(DC->window_width + SCALE - 1) / SCALE, (DC->window_height + SCALE - 1) / SCALE);
	GAME_ASSERT(layer != nullptr, "failed to create pixel layer.");
	return layer;
}

void
PixelCanvas::init() {
	canvas = create_layer();
}

void
PixelCanvas::destroy() {
	if(canvas) al_destroy_bitmap(canvas);
	canvas = nullptr;
}

void
PixelCanvas::begin(const Point &camera) {
	screen = al_get_target_bitmap();
	al_set_target_bitmap(canvas);
	ALLEGRO_TRANSFORM view;
	al_identity_transform(&view);
	al_translate_transform(&view, -camera.x, -camera.y);
	al_scale_transform(&view, 1. / SCALE, 1. / SCALE);
	al_use_transform(&view);
}

void
PixelCanvas::end() {
	int w = al_get_bitmap_width(canvas), h = al_get_bitmap_height(canvas);
	al_set_target_bitmap(screen);
	al_draw_scaled_bitmap(canvas, 0, 0, w, h, 0, 0, w * SCALE, h * SCALE, 0);
}
