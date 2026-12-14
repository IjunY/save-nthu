#include "ResultScene.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

ResultScene::ResultScene() :
	won{DataCenter::get_instance()->zone_won},
	next{640, 430, 320, 52, won ? "下一區" : "重新挑戰"},
	menu{640, 500, 320, 52, "回主選單"} {}

SceneType
ResultScene::update() {
	if(next.is_clicked()) {
		DataCenter *DC = DataCenter::get_instance();
		if(won) ++DC->zone;
		DC->retry = !won;
		return SceneType::BATTLE;
	}
	if(menu.is_clicked()) return SceneType::MENU;
	return SceneType::RESULT;
}

void
ResultScene::draw() {
	FontCenter *FC = FontCenter::get_instance();
	al_clear_to_color(won ? al_map_rgb(74, 60, 36) : al_map_rgb(0, 0, 0));
	if(won)
		al_draw_text(FC->cubic[FontSize::TITLE], al_map_rgb(255, 236, 190), 640, 220, ALLEGRO_ALIGN_CENTRE, "來電了！");
	else
		al_draw_text(FC->cubic[FontSize::LARGE], al_map_rgb(200, 200, 210), 640, 240, ALLEGRO_ALIGN_CENTRE,
			"你害清大繼續停電了……");
	next.draw();
	menu.draw();
}
