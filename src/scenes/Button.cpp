#include "Button.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/PixelCanvas.h"
#include <allegro5/allegro_primitives.h>

Button::Button(double cx, double cy, double w, double h, const std::string &label) :
	label{label}, region{cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2} {}

bool
Button::is_hovered() const {
	return region.overlap(DataCenter::get_instance()->mouse);
}

bool
Button::is_clicked() const {
	return is_hovered() && DataCenter::get_instance()->mouse_pressed(1);
}

void
Button::draw() const {
	ALLEGRO_FONT *font = FontCenter::get_instance()->cubic[FontSize::MEDIUM];
	bool hovered = is_hovered();
	constexpr int S = PixelCanvas::SCALE;
	// Two overlapping rectangles leave the corners out, like a pixel art frame.
	ALLEGRO_COLOR frame = hovered ? al_map_rgb(254, 174, 52) : al_map_rgb(181, 80, 136);
	al_draw_filled_rectangle(region.x1 + S, region.y1, region.x2 - S, region.y2, frame);
	al_draw_filled_rectangle(region.x1, region.y1 + S, region.x2, region.y2 - S, frame);
	al_draw_filled_rectangle(region.x1 + S, region.y1 + S, region.x2 - S, region.y2 - S,
		hovered ? al_map_rgb(104, 56, 108) : al_map_rgb(38, 43, 68));
	al_draw_text(font, al_map_rgb(255, 255, 255),
		region.center_x(), region.center_y() - al_get_font_line_height(font) / 2., ALLEGRO_ALIGN_CENTRE, label.c_str());
}
