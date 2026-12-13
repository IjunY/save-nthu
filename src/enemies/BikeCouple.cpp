#include "BikeCouple.h"
#include "../Player.h"
#include "../data/DataCenter.h"
#include "../world/Level.h"

namespace BikeCoupleSetting {
	constexpr double charge_dist = 5 * Level::TILE;
	constexpr double charge_speed = 9;
	constexpr double windup_time = 0.5;
	constexpr double charge_time = 0.8;
	constexpr double rest_time = 1.2;
	constexpr int dmg = 4;
}

BikeCouple::BikeCouple(const Point &p) : Enemy{p, {"bike_couple", false, 35, 2, 20}} {}

void
BikeCouple::change_state(STATE next, double time) {
	state = next;
	state_timer = time;
}

void
BikeCouple::move() {
	using namespace BikeCoupleSetting;
	state_timer -= DataCenter::get_instance()->dt();
	switch(state) {
		case STATE::RIDE: {
			walk_to(known_position(), stats.speed);
			if(DataCenter::get_instance()->player->is_hidden()) break;
			if(Point::dist(center(), known_position()) < charge_dist) change_state(STATE::WINDUP, windup_time);
			break;
		} case STATE::WINDUP: {
			charge_angle = Point::angle(center(), known_position());
			if(state_timer <= 0) change_state(STATE::CHARGE, charge_time);
			break;
		} case STATE::CHARGE: {
			walk_to(center().moved(charge_angle, Level::TILE), charge_speed);
			if(state_timer <= 0) change_state(STATE::REST, rest_time);
			break;
		} case STATE::REST: {
			if(state_timer <= 0) change_state(STATE::RIDE, 0);
			break;
		}
	}
}

void
BikeCouple::attack() {
	if(state == STATE::CHARGE && touches_player())
		DataCenter::get_instance()->player->hurt(BikeCoupleSetting::dmg);
}
