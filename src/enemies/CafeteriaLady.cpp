#include "CafeteriaLady.h"
#include "../Player.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../world/OilPuddle.h"
#include <algorithm>

namespace CafeteriaLadySetting {
	constexpr double oil_period = 0.5;
	constexpr double grab_period = 2;
	constexpr int min_cells = 1, max_cells = 3;
}

CafeteriaLady::CafeteriaLady(const Point &p) : Enemy{p, {"cafeteria_lady", false, 40, 2.4, 20}} {}

void
CafeteriaLady::move() {
	Point before = center();
	walk_to(known_position(), stats.speed);
	if(Point::dist(before, center()) > 0.1 && tick(oil_timer, CafeteriaLadySetting::oil_period))
		DataCenter::get_instance()->oil_puddles.push_back(std::make_unique<OilPuddle>(center()));
}

void
CafeteriaLady::attack() {
	using namespace CafeteriaLadySetting;
	grab_timer = std::max(0.0, grab_timer - DataCenter::get_instance()->dt());
	if(grab_timer > 0 || !touches_player()) return;
	grab_timer = grab_period;
	DataCenter::get_instance()->player->hurt(rand_int(min_cells, max_cells) * Player::HP_PER_CELL);
}
