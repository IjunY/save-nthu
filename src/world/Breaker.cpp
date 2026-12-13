#include "Breaker.h"
#include "Level.h"
#include "../Player.h"
#include "../Sprite.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/PixelCanvas.h"
#include <allegro5/allegro_primitives.h>

namespace BreakerSetting {
	constexpr char img_path[] = "./assets/image/object/breaker.png";
	constexpr double repair_time = 5;
	constexpr double reach = 1.5 * Level::TILE;
	constexpr double spawn_period = 2.5;
}

Breaker::Breaker(const Point &p) {
	shape.reset(new Rectangle{p.x - 18, p.y - 22, p.x + 18, p.y + 22});
}

bool
Breaker::in_reach() const {
	return Point::dist(center(), DataCenter::get_instance()->player->center()) <= BreakerSetting::reach;
}

void
Breaker::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(is_repaired() || !DC->key_state[ALLEGRO_KEY_E] || !in_reach()) return;
	progress += DC->dt() / BreakerSetting::repair_time;
	spawn_timer += DC->dt();
	if(spawn_timer >= BreakerSetting::spawn_period) {
		spawn_timer = 0;
		DC->level->spawn_reinforcement();
	}
	if(is_repaired()) debug_log("<Breaker> repaired.\n");
}

void
Breaker::draw() {
	Sprite::draw_cell(BreakerSetting::img_path, is_repaired() ? 1 : 0, center(), PixelCanvas::SCALE);
}

void
Breaker::draw_prompt() const {
	if(is_repaired()) return;
	Point p = center();
	if(in_reach())
		FontCenter::get_instance()->draw_outlined(FontSize::LARGE, al_map_rgb(255, 255, 255),
			p.x, p.y - 84, ALLEGRO_ALIGN_CENTRE | ALLEGRO_ALIGN_INTEGER, "Hold E");
	if(progress > 0) {
		al_draw_filled_rectangle(p.x - 33, p.y - 42, p.x + 33, p.y - 27, al_map_rgb(24, 20, 37));
		al_draw_filled_rectangle(p.x - 30, p.y - 39, p.x - 30 + PixelCanvas::snap(60 * progress), p.y - 30, al_map_rgb(99, 199, 77));
	}
}
