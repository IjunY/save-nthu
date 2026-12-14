#include "Intro.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/PixelCanvas.h"
#include "../world/Level.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <allegro5/allegro_primitives.h>

namespace IntroSetting {
	constexpr double chars_per_second = 30;
	constexpr double width = 880;
	constexpr double padding = 56;
	constexpr double header_height = 148; // title, room names and the line below them
	constexpr double line_height = 40;
	constexpr double footer_height = 92;
	constexpr const char *numerals[] = {"一", "二", "三", "四", "五", "六"};
	static_assert(sizeof(numerals) / sizeof(numerals[0]) == Level::ZONE_COUNT, "every zone needs a numeral.");
}

// Story lines are UTF-8, so they are typed out by character, not by byte.
static int char_count(const std::string &s) {
	ALLEGRO_USTR_INFO info;
	return al_ustr_length(al_ref_cstr(&info, s.c_str()));
}

static std::string first_chars(const std::string &s, int n) {
	ALLEGRO_USTR_INFO info;
	return s.substr(0, al_ustr_offset(al_ref_cstr(&info, s.c_str()), n));
}

bool
Intro::line_done() const {
	const auto &story = DataCenter::get_instance()->level->story;
	return line >= story.size() || typed >= char_count(story[line]);
}

bool
Intro::update() {
	DataCenter *DC = DataCenter::get_instance();
	const auto &story = DC->level->story;
	time += DC->dt();
	// Wait for the button to be released, otherwise the click that starts the fight also fires.
	if(done) return !DC->mouse_state[1];
	if(line < story.size())
		typed = std::min(typed + IntroSetting::chars_per_second * DC->dt(), static_cast<double>(char_count(story[line])));
	if(DC->key_pressed(ALLEGRO_KEY_ESCAPE)) done = true;
	if(!DC->mouse_pressed(1) && !DC->key_pressed(ALLEGRO_KEY_ENTER) && !DC->key_pressed(ALLEGRO_KEY_PAD_ENTER)) return false;
	if(!line_done()) typed = char_count(story[line]);
	else if(line + 1 < story.size()) {
		++line;
		typed = 0;
	} else done = true;
	return false;
}

void
Intro::draw() const {
	using namespace IntroSetting;
	if(done) return;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const Level &level = *DC->level;
	ALLEGRO_FONT *font = FC->cubic[FontSize::MEDIUM];
	constexpr int S = PixelCanvas::SCALE;

	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_premul_rgba(0, 0, 0, 150));
	double h = header_height + level.story.size() * line_height + footer_height;
	double x1 = PixelCanvas::snap((DC->window_width - width) / 2), x2 = x1 + width;
	double y1 = PixelCanvas::snap((DC->window_height - h) / 2), y2 = y1 + PixelCanvas::snap(h);
	ALLEGRO_COLOR frame = al_map_rgb(181, 80, 136), rule = al_map_rgb(58, 68, 102);
	al_draw_filled_rectangle(x1 + S, y1, x2 - S, y2, frame);
	al_draw_filled_rectangle(x1, y1 + S, x2, y2 - S, frame);
	al_draw_filled_rectangle(x1 + S, y1 + S, x2 - S, y2 - S, al_map_rgb(24, 20, 37));

	double cx = (x1 + x2) / 2;
	std::string title = std::string("第") + numerals[DC->zone - 1] + "區　" + Level::zone_names[DC->zone - 1];
	al_draw_text(FC->cubic[FontSize::LARGE], al_map_rgb(255, 236, 190), cx, y1 + 28, ALLEGRO_ALIGN_CENTRE, title.c_str());
	std::string rooms;
	for(const Room &room : level.rooms) rooms += (rooms.empty() ? "" : "・") + room.name;
	al_draw_text(font, al_map_rgb(192, 203, 220), cx, y1 + 80, ALLEGRO_ALIGN_CENTRE, rooms.c_str());
	al_draw_filled_rectangle(x1 + padding, y1 + 124, x2 - padding, y1 + 124 + S, rule);

	double y = y1 + header_height;
	for(size_t i = 0; i < level.story.size() && i <= line; ++i, y += line_height) {
		std::string text = i < line ? level.story[i] : first_chars(level.story[i], static_cast<int>(typed));
		al_draw_text(font, al_map_rgb(255, 255, 255), x1 + padding, y, ALLEGRO_ALIGN_LEFT, text.c_str());
	}

	double footer = y1 + header_height + level.story.size() * line_height + 16;
	al_draw_filled_rectangle(x1 + padding, footer, x2 - padding, footer + S, rule);
	al_draw_text(font, al_map_rgb(254, 231, 97), x1 + padding, footer + 24, ALLEGRO_ALIGN_LEFT, ("目標：" + level.goal_text()).c_str());
	bool last = line + 1 >= level.story.size();
	if(line_done() && std::fmod(time, 1) < 0.6)
		al_draw_text(font, al_map_rgb(255, 255, 255), x2 - padding, footer + 24, ALLEGRO_ALIGN_RIGHT, last ? "開始戰鬥 ▼" : "繼續 ▼");
	al_draw_text(font, al_map_rgb(139, 155, 180), DC->window_width / 2., y2 + 24, ALLEGRO_ALIGN_CENTRE, "Enter／左鍵：繼續　　Esc：跳過");
}
