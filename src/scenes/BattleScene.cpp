#include "BattleScene.h"
#include "../Player.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/LightCenter.h"
#include "../data/OperationCenter.h"
#include "../data/PixelCanvas.h"
#include "../enemies/Enemy.h"
#include "../weapons/Bullet.h"
#include "../weapons/Grenade.h"
#include "../world/AreaAttack.h"
#include "../world/Level.h"
#include "../world/OilPuddle.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace BattleSetting {
	constexpr double restore_interval = 0.2;
	constexpr double restore_hold_time = 1.5;
	constexpr double ko_time = 1.5;
}

BattleScene::BattleScene() : resume{640, 360, 280, 52, "繼續"}, menu{640, 430, 280, 52, "回主選單"} {
	DataCenter *DC = DataCenter::get_instance();
	DC->start_battle(DC->zone);
	if(DC->retry) state = STATE::PLAYING;
	DC->retry = false;
}

SceneType
BattleScene::update() {
	DataCenter *DC = DataCenter::get_instance();
	bool toggle_pause = DC->key_pressed(ALLEGRO_KEY_ESCAPE) || DC->key_pressed(ALLEGRO_KEY_P);
	state_time += DC->dt();
	switch(state) {
		case STATE::INTRO: {
			// Only the lamps move, so the ghost fires keep flickering behind the story.
			for(auto &lamp : DC->level->lamps) lamp->update();
			if(intro.update()) state = STATE::PLAYING;
			break;
		} case STATE::PLAYING: {
			if(toggle_pause) {
				state = STATE::PAUSED;
				break;
			}
			OperationCenter::get_instance()->update();
			if(DC->zone == 1) tutorial.update();
			if(DC->player->HP <= 0) {
				state = STATE::KO;
				state_time = 0;
				DC->player->clear_effects();
			} else if(DC->level->is_complete()) start_restoring();
			break;
		} case STATE::PAUSED: {
			if(toggle_pause || resume.is_clicked()) state = STATE::PLAYING;
			if(menu.is_clicked()) return SceneType::MENU;
			break;
		} case STATE::RESTORING: {
			while(restored < restore_order.size() && state_time >= restored * BattleSetting::restore_interval)
				restore_order[restored++]->restore();
			double total = restore_order.size() * BattleSetting::restore_interval + BattleSetting::restore_hold_time;
			if(state_time >= total) return finish(true);
			break;
		} case STATE::KO: {
			if(state_time >= BattleSetting::ko_time) return finish(false);
			break;
		}
	}
	return SceneType::BATTLE;
}

void
BattleScene::start_restoring() {
	DataCenter *DC = DataCenter::get_instance();
	debug_log("<BattleScene> zone %d restored\n", DC->zone);
	state = STATE::RESTORING;
	state_time = 0;
	DC->player->clear_effects();
	DC->enemies.clear();
	DC->bullets.clear();
	DC->area_attacks.clear();
	for(auto &lamp : DC->level->lamps) restore_order.push_back(lamp.get());
	Point p = DC->player->center();
	std::sort(restore_order.begin(), restore_order.end(), [&p](const Lamp *a, const Lamp *b) {
		return Point::dist2(a->center(), p) < Point::dist2(b->center(), p);
	});
}

SceneType
BattleScene::finish(bool won) {
	DataCenter *DC = DataCenter::get_instance();
	DC->zone_won = won;
	if(won) {
		DC->cleared_zones = std::max(DC->cleared_zones, DC->zone);
		DC->write_save();
		if(DC->zone == Level::ZONE_COUNT) return SceneType::ENDING;
	}
	return SceneType::RESULT;
}

void
BattleScene::draw() {
	DataCenter *DC = DataCenter::get_instance();
	OperationCenter *OC = OperationCenter::get_instance();
	PixelCanvas *canvas = PixelCanvas::get_instance();
	// Player and screen center are snapped separately, otherwise the player jitters while walking.
	Point p = PixelCanvas::snap(DC->player->center());
	Point half = PixelCanvas::snap(Point{DC->window_width / 2., DC->window_height / 2.});
	DC->camera = Point{p.x - half.x, p.y - half.y};

	// The light map darkens everything drawn before it, so the order here matters.
	canvas->begin(DC->camera);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	OC->draw();
	LightCenter::get_instance()->draw();
	if(DC->level->hazard == Hazard::FOG)
		al_draw_filled_rectangle(DC->camera.x, DC->camera.y,
			DC->camera.x + DC->window_width + PixelCanvas::SCALE, DC->camera.y + DC->window_height, al_premul_rgba(120, 130, 150, 60));
	OC->draw_overlay();
	canvas->end();
	ui.draw();
	if(DC->zone == 1 && state == STATE::PLAYING) tutorial.draw();

	if(state == STATE::INTRO) intro.draw();
	else if(state == STATE::PAUSED) {
		al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_premul_rgba(0, 0, 0, 150));
		al_draw_text(FontCenter::get_instance()->cubic[FontSize::LARGE], al_map_rgb(255, 255, 255),
			640, 260, ALLEGRO_ALIGN_CENTRE, "暫停");
		resume.draw();
		menu.draw();
	} else if(state == STATE::KO) {
		int alpha = 255 * std::min(1.0, state_time / BattleSetting::ko_time);
		al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_premul_rgba(0, 0, 0, alpha));
	}
}
