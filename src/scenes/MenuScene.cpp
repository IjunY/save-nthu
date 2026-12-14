#include "MenuScene.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/PixelCanvas.h"
#include "../Sprite.h"
#include "../world/Level.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_primitives.h>

MenuScene::MenuScene() :
	start{640, 360, 320, 52, "開始遊戲"},
	level_select{640, 424, 320, 52, "關卡選擇"},
	tutorial{640, 488, 320, 52, "教學"},
	settings{640, 552, 320, 52, "設定"},
	quit{640, 616, 320, 52, "離開遊戲"} {}

SceneType
MenuScene::update() {
	DataCenter *DC = DataCenter::get_instance();
	time += DC->dt();
	if(start.is_clicked()) {
		DC->zone = std::min(DC->cleared_zones + 1, Level::ZONE_COUNT);
		return SceneType::BATTLE;
	}
	if(tutorial.is_clicked()) {
		DC->zone = 1;
		return SceneType::BATTLE;
	}
	if(level_select.is_clicked()) return SceneType::LEVEL_SELECT;
	if(settings.is_clicked()) return SceneType::SETTINGS;
	if(quit.is_clicked()) return SceneType::EXIT;
	return SceneType::MENU;
}

void
MenuScene::draw() {
	FontCenter *FC = FontCenter::get_instance();
	PixelCanvas *canvas = PixelCanvas::get_instance();
	canvas->begin();
	al_clear_to_color(al_map_rgb(24, 20, 37));
	// silhouette of the main gate
	ALLEGRO_COLOR gate = al_map_rgb(38, 43, 68);
	al_draw_filled_rectangle(0, 639, 1284, 720, gate);
	al_draw_filled_rectangle(219, 249, 309, 639, gate);
	al_draw_filled_rectangle(969, 249, 1059, 639, gate);
	al_draw_filled_rectangle(180, 210, 1098, 261, gate);
	// ghost fires
	const double fires[][2] = {{120, 615}, {264, 186}, {429, 615}, {858, 615}, {1014, 186}, {1170, 615}};
	for(int i = 0; i < 6; ++i) {
		double flicker = std::sin(time * (3 + i * 0.7) + i);
		al_draw_filled_circle(fires[i][0], fires[i][1], 60 + 9 * flicker, al_premul_rgba(181, 80, 136, 45));
		al_draw_filled_circle(fires[i][0], fires[i][1], 36 + 6 * flicker, al_premul_rgba(181, 80, 136, 70));
		// Row 4 holds the street lamps of Chenggong Lake.
		Sprite::draw_cell("./assets/image/object/lamp.png", flicker > 0 ? 1 : 2, Point{fires[i][0], fires[i][1]}, PixelCanvas::SCALE, 4);
	}
	canvas->end();
	al_draw_text(FC->cubic[FontSize::TITLE], al_map_rgb(255, 255, 255), 640, 45, ALLEGRO_ALIGN_CENTRE, "清華保衛戰");
	al_draw_text(FC->cubic[FontSize::LARGE], al_map_rgb(246, 117, 122), 640, 141, ALLEGRO_ALIGN_CENTRE, "LIGHTS OUT");
	for(const Button *button : {&start, &level_select, &tutorial, &settings, &quit}) button->draw();
}
