#include "Tutorial.h"
#include "../Player.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../world/Level.h"
#include <algorithm>

namespace {
	struct Step {
		const char *hint;
		bool (*is_done)(DataCenter *DC);
	};

	const Step steps[] = {
		{"用 WASD 移動", [](DataCenter *DC) {
			return Point::dist(DC->player->center(), DC->level->player_start) > 2 * Level::TILE;
		}},
		{"用滑鼠瞄準，按左鍵射擊", [](DataCenter *DC) {
			return DC->player->glow_timer > 0;
		}},
		{"射熄紫色的妖火燈，製造陰影", [](DataCenter *DC) {
			auto &lamps = DC->level->lamps;
			return std::any_of(lamps.begin(), lamps.end(), [](auto &lamp) { return lamp->needs_relight(); });
		}},
		{"躲進黑暗：敵人無法鎖定你，但開火會暴露位置", [](DataCenter *DC) {
			return DC->player->is_hidden();
		}},
		{"清光房間裡的敵人才能開門，找到配電箱後按住 E 修復", [](DataCenter *DC) {
			return DC->level->is_complete();
		}},
	};
	constexpr size_t step_count = sizeof(steps) / sizeof(steps[0]);
}

void
Tutorial::update() {
	if(step < step_count && steps[step].is_done(DataCenter::get_instance())) ++step;
}

void
Tutorial::draw() const {
	if(step >= step_count) return;
	FontCenter::get_instance()->draw_outlined(FontSize::MEDIUM, al_map_rgb(254, 231, 97), 640, 560, ALLEGRO_ALIGN_CENTRE, steps[step].hint);
}
