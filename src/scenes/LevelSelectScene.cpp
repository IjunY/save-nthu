#include "LevelSelectScene.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/PixelCanvas.h"
#include "../world/Level.h"
#include <allegro5/allegro_primitives.h>

namespace LevelSelectSetting {
	// Rough positions on the campus map.
	constexpr double zone_pos[Level::ZONE_COUNT][2] = {
		{250, 540}, {470, 250}, {560, 450}, {820, 520}, {760, 260}, {1050, 340}
	};
}

LevelSelectScene::LevelSelectScene() : back{120, 60, 160, 48, "Back"} {
	for(int i = 0; i < Level::ZONE_COUNT; ++i) {
		const double *p = LevelSelectSetting::zone_pos[i];
		zones.emplace_back(p[0], p[1], 240, 56, Level::zone_names[i]);
	}
}

SceneType
LevelSelectScene::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(back.is_clicked() || DC->key_pressed(ALLEGRO_KEY_ESCAPE)) return SceneType::MENU;
	for(int i = 0; i < Level::ZONE_COUNT; ++i) {
		if(i > DC->cleared_zones || !zones[i].is_clicked()) continue;
		DC->zone = i + 1;
		return SceneType::BATTLE;
	}
	return SceneType::LEVEL_SELECT;
}

void
LevelSelectScene::draw() {
	using LevelSelectSetting::zone_pos;
	DataCenter *DC = DataCenter::get_instance();
	PixelCanvas *canvas = PixelCanvas::get_instance();
	canvas->begin();
	al_clear_to_color(al_map_rgb(24, 20, 37));
	for(int i = 0; i + 1 < Level::ZONE_COUNT; ++i)
		al_draw_line(zone_pos[i][0], zone_pos[i][1], zone_pos[i + 1][0], zone_pos[i + 1][1],
			i < DC->cleared_zones ? al_map_rgb(254, 231, 97) : al_map_rgb(58, 68, 102), 2 * PixelCanvas::SCALE);
	for(int i = 0; i < DC->cleared_zones; ++i)
		for(double r : {150, 108})
			al_draw_filled_circle(zone_pos[i][0], zone_pos[i][1], r, al_premul_rgba(254, 231, 97, 40));
	canvas->end();
	al_draw_text(FontCenter::get_instance()->cubic[FontSize::LARGE], al_map_rgb(255, 255, 255),
		640, 40, ALLEGRO_ALIGN_CENTRE, "Campus Map");
	for(int i = 0; i < Level::ZONE_COUNT; ++i) {
		double x = zone_pos[i][0], y = zone_pos[i][1];
		zones[i].draw();
		if(i > DC->cleared_zones)
			al_draw_filled_rectangle(x - 120, y - 28, x + 120, y + 28, al_premul_rgba(24, 20, 37, 190));
	}
	back.draw();
}
