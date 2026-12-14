#ifndef SPRITE_H_INCLUDED
#define SPRITE_H_INCLUDED

#include <string>
#include <allegro5/color.h>
#include "shapes/Point.h"

/**
 * An animated character. A sheet has one row per direction (down, left, right, up) and one column
 * per animation frame. Frames are square, so their size and number follow from the image size.
 */
class Sprite
{
public:
	// hovers: keeps animating while standing still.
	Sprite(const std::string &path, bool hovers = false) : path{path}, hovers{hovers} {}
	void set_sheet(const std::string &path) { this->path = path; }
	// Call once per frame: picks the direction and animation frame from the movement.
	void track(const Point &pos, double dt);
	void face(double angle);
	// The bottom of the sprite is aligned with the bottom of the hit box.
	void draw(const Point &center, double hitbox_radius, ALLEGRO_COLOR tint) const;
	// Size of the cells of object, tile and UI images.
	static constexpr int CELL = 16;
	// Draws one cell of an image laid out as a grid of CELL x CELL cells.
	static void draw_cell(const std::string &path, int cell, const Point &center, int scale, int row = 0);
private:
	enum Row { DOWN, LEFT, RIGHT, UP, ROW_MAX };
	std::string path;
	bool hovers;
	Row row = DOWN;
	double time = 0;
	bool tracked = false;
	Point last_pos;
};

#endif
