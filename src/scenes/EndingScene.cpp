#include "EndingScene.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace EndingSetting {
	constexpr double lights_time = 4;
	constexpr double scroll_speed = 50;
	constexpr int line_height = 60;
	constexpr const char *credits[] = {
		"Power restored to all of NTHU", "", "LIGHTS OUT", "Save NTHU", "", "Made by Group 9",
		"Introduction to Programming II", "", "Thanks for playing!"
	};
}

SceneType
EndingScene::update() {
	DataCenter *DC = DataCenter::get_instance();
	time += DC->dt();
	if(time > EndingSetting::lights_time && (DC->mouse_pressed(1) || DC->key_pressed(ALLEGRO_KEY_ESCAPE)))
		return SceneType::MENU;
	return SceneType::ENDING;
}

void
EndingScene::draw() {
	using namespace EndingSetting;
	al_clear_to_color(al_map_rgb(18, 20, 44));
	// campus skyline whose windows light up from left to right
	const int heights[] = {140, 220, 170, 260, 190, 300, 210, 160};
	int lit_until = 1280 * std::min(1.0, time / lights_time);
	for(int i = 0; i < 8; ++i) {
		int x = i * 160 + 8, top = 720 - heights[i];
		al_draw_filled_rectangle(x, top, x + 144, 720, al_map_rgb(34, 36, 64));
		for(int wx = x + 16; wx < x + 130; wx += 30)
			for(int wy = top + 18; wy < 700; wy += 34)
				al_draw_filled_rectangle(wx, wy, wx + 16, wy + 18, wx < lit_until ? al_map_rgb(255, 226, 150) : al_map_rgb(22, 22, 40));
	}
	if(time < lights_time) return;
	double y = 400 - (time - lights_time) * scroll_speed;
	// Stop scrolling when the last line reaches the middle of the sky.
	constexpr int count = sizeof(credits) / sizeof(credits[0]);
	y = std::max(y, 200.0 - (count - 1) * line_height);
	for(const char *line : credits) {
		if(y > 0 && y < 380)
			al_draw_text(FontCenter::get_instance()->cubic[FontSize::LARGE], al_map_rgb(255, 255, 255),
				640, y, ALLEGRO_ALIGN_CENTRE, line);
		y += line_height;
	}
}
