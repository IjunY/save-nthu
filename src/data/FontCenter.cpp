#include "FontCenter.h"
#include <allegro5/allegro_ttf.h>
#include "../Utils.h"

namespace FontSetting {
	constexpr char cubic_font_path[] = "./assets/font/Cubic_11.ttf";
}

void
FontCenter::init() {
	for(const int &fs : FontSize::list) {
		cubic[fs] = al_load_ttf_font(FontSetting::cubic_font_path, fs, ALLEGRO_TTF_MONOCHROME | ALLEGRO_TTF_NO_AUTOHINT);
		GAME_ASSERT(cubic[fs] != nullptr, "cannot load font: %s.", FontSetting::cubic_font_path);
	}
}

void
FontCenter::draw_outlined(int size, ALLEGRO_COLOR color, double x, double y, int align, const std::string &text) const {
	ALLEGRO_FONT *font = cubic.at(size);
	int d = size / 12; // one font pixel
	for(int dx = -d; dx <= d; dx += d)
		for(int dy = -d; dy <= d; dy += d)
			if(dx != 0 || dy != 0) al_draw_text(font, al_map_rgb(24, 20, 37), x + dx, y + dy, align, text.c_str());
	al_draw_text(font, color, x, y, align, text.c_str());
}

FontCenter::~FontCenter() {
	for(auto &[size, font] : cubic)
		al_destroy_font(font);
}
