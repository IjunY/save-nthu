#include "NessieBoss.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../world/AreaAttack.h"
#include "../world/Lamp.h"
#include "../world/Level.h"
#include <algorithm>

namespace NessieSetting {
	constexpr double tentacle_HP = 60;
	constexpr double stay_time = 6;
	constexpr double switch_time = 0.8;
	constexpr double broken_time = 2.5;
	// New tentacles appear at one of the closest shore tiles.
	constexpr int shore_choices = 8;

	constexpr double slam_period = 2.5;
	constexpr double slam_warn = 0.8;
	constexpr double slam_radius = 1.2 * Level::TILE;
	constexpr int slam_dmg = 2;

	constexpr double sweep_cooldown = 5;
	constexpr double sweep_warn = 1;
	constexpr double sweep_radius = 2.5 * Level::TILE;
	constexpr int sweep_dmg = 4;

	constexpr double mist_cooldown = 15;
	constexpr double mist_time = 6;
	constexpr int mist_summons = 4;
}

NessieBoss::NessieBoss(const Point &p) :
	Boss{p, {"nessie", true, 300, 0, 30}, "Nessie"},
	tentacle_HP{NessieSetting::tentacle_HP},
	stay_timer{NessieSetting::stay_time}, slam_timer{NessieSetting::slam_period}
{
	skills = {
		{NessieSetting::sweep_cooldown, NessieSetting::sweep_cooldown, [this] { sweep(); }},
		{NessieSetting::mist_cooldown, NessieSetting::mist_cooldown, [this] { mist(); }},
	};
}

void
NessieBoss::take_damage(double dmg) {
	Boss::take_damage(dmg);
	tentacle_HP -= dmg;
	if(tentacle_HP <= 0) submerge(NessieSetting::broken_time);
}

void
NessieBoss::submerge(double time) {
	hidden_timer = time;
	tentacle_HP = NessieSetting::tentacle_HP;
}

void
NessieBoss::emerge() {
	std::vector<Point> shore = DataCenter::get_instance()->level->shore_tiles();
	if(shore.empty()) return;
	Point target = known_position();
	std::sort(shore.begin(), shore.end(), [&target](const Point &a, const Point &b) {
		return Point::dist2(a, target) < Point::dist2(b, target);
	});
	int choices = std::min<int>(shore.size(), NessieSetting::shore_choices);
	set_center(shore[rand_int(0, choices - 1)]);
}

void
NessieBoss::move() {
	if(hidden_timer > 0) {
		hidden_timer -= DataCenter::get_instance()->dt();
		if(hidden_timer <= 0) {
			emerge();
			stay_timer = NessieSetting::stay_time;
		}
	} else if(tick(stay_timer, NessieSetting::stay_time)) submerge(NessieSetting::switch_time);
}

void
NessieBoss::attack() {
	using namespace NessieSetting;
	if(!is_hittable() || !tick(slam_timer, slam_period)) return;
	DataCenter::get_instance()->area_attacks.push_back(
		std::make_unique<AreaAttack>(known_position(), slam_radius, slam_warn, slam_dmg));
}

void
NessieBoss::sweep() {
	using namespace NessieSetting;
	if(!is_hittable()) return;
	Point front = center().moved(Point::angle(center(), known_position()), sweep_radius);
	DataCenter::get_instance()->area_attacks.push_back(
		std::make_unique<AreaAttack>(front, sweep_radius, sweep_warn, sweep_dmg));
}

void
NessieBoss::mist() {
	for(auto &lamp : DataCenter::get_instance()->level->lamps) lamp->extinguish(NessieSetting::mist_time);
	summon(EnemyType::ZOMBIE_STUDENT, NessieSetting::mist_summons);
}

void
NessieBoss::draw() {
	if(is_hittable()) Boss::draw();
}
