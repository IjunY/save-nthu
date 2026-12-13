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
		{"Move with WASD", [](DataCenter *DC) {
			return Point::dist(DC->player->center(), DC->level->player_start) > 2 * Level::TILE;
		}},
		{"Aim with the mouse and fire with the left button", [](DataCenter *DC) {
			return DC->player->glow_timer > 0;
		}},
		{"Shoot out a purple ghost lamp to create a shadow", [](DataCenter *DC) {
			auto &lamps = DC->level->lamps;
			return std::any_of(lamps.begin(), lamps.end(), [](auto &lamp) { return lamp->needs_relight(); });
		}},
		{"Hide in the dark: enemies cannot lock on to you, but firing gives you away", [](DataCenter *DC) {
			return DC->player->is_hidden();
		}},
		{"Clear each room to open the doors, then find the breaker and hold E to repair it", [](DataCenter *DC) {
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
