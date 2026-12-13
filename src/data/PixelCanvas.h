#ifndef PIXELCANVAS_H_INCLUDED
#define PIXELCANVAS_H_INCLUDED

#include <cmath>
#include <allegro5/allegro.h>
#include "../shapes/Point.h"

/**
 * Everything drawn between begin() and end() uses the usual coordinates, but lands on a bitmap that
 * is SCALE times smaller. end() enlarges it without smoothing, which gives the pixel art look.
 */
class PixelCanvas
{
public:
	// One art pixel covers SCALE x SCALE units, so a 16x16 sprite fills one 48x48 tile.
	static constexpr int SCALE = 3;
	// Positions must be snapped to art pixels, otherwise sprites lose or repeat rows while moving.
	static double snap(double v) { return std::round(v / SCALE) * SCALE; }
	static Point snap(const Point &p) { return Point{snap(p.x), snap(p.y)}; }
	static PixelCanvas *get_instance() {
		static PixelCanvas PC;
		return &PC;
	}
	void init();
	void destroy();
	void begin(const Point &camera = Point{});
	void end();
	ALLEGRO_BITMAP *create_layer() const;
private:
	PixelCanvas() : canvas{nullptr}, screen{nullptr} {}
	ALLEGRO_BITMAP *canvas;
	ALLEGRO_BITMAP *screen;
};

#endif
