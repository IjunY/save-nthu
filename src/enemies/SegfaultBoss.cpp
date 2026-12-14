#include "SegfaultBoss.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../world/AreaAttack.h"
#include "../world/Lamp.h"
#include "../world/Level.h"
#include <algorithm>

namespace SegfaultSetting {
	constexpr double radius = 60;
	constexpr double phase_two_ratio = 0.5;
	constexpr double phase_one_defense = 0.75; // damage multiplier
	constexpr double light_radius[] = {6 * Level::TILE, 2.5 * Level::TILE};
	constexpr double phase_one_speed = 0.6, phase_two_speed = 1.6;
	constexpr double wander_dist = 2 * Level::TILE;
	constexpr double wander_period = 3;
	constexpr double relight_period = 12;
	constexpr double teleport_period = 6;

	constexpr double stack_cooldown = 8;
	constexpr double stack_warn = 1.2;
	constexpr int stack_dmg = 6;

	constexpr double loop_cooldown = 10;
	constexpr double loop_time = 4;
	constexpr double loop_shot_period = 0.08;
	constexpr double loop_turn = 0.3;
	constexpr double bullet_speed = 4.5;
	constexpr int bullet_dmg = 2;

	constexpr double illumination_cooldown = 20;
	constexpr double illumination_time = 5;

	constexpr double fault_cooldown = 7;
	constexpr int fault_tiles = 6;
	constexpr double fault_warn = 1;
	constexpr double fault_radius = 1.2 * Level::TILE;
	constexpr int fault_dmg = 4;

	constexpr double leak_cooldown = 10;
	constexpr int leak_first = 2, leak_max = 5;

	constexpr double dump_ratio = 0.15;
	constexpr int dump_bullets = 48;
}

SegfaultBoss::SegfaultBoss(const Point &p) :
	Boss{p, {"segfault", true, 800, SegfaultSetting::phase_one_speed, SegfaultSetting::radius}, "Segfault 巨獸"},
	home{p}, move_target{p}, relight_timer{SegfaultSetting::relight_period}, leak_count{SegfaultSetting::leak_first}
{
	using namespace SegfaultSetting;
	skills = {
		{stack_cooldown, 3, [this] { stack_overflow(); }},
		{loop_cooldown, 6, [this] { infinite_loop(); }},
		{illumination_cooldown, 12, [this] { global_illumination(); }},
	};
}

void
SegfaultBoss::update() {
	// The phase must change before Boss::update() loops over the skills that it replaces.
	if(phase == 1 && HP <= stats.HP * SegfaultSetting::phase_two_ratio) enter_phase_two();
	if(!core_dumped && HP <= stats.HP * SegfaultSetting::dump_ratio) core_dump();
	Boss::update();
}

void
SegfaultBoss::enter_phase_two() {
	using namespace SegfaultSetting;
	debug_log("<SegfaultBoss> phase 2\n");
	phase = 2;
	sprite.set_sheet(sprite_path("segfault_broken"));
	loop_timer = 0;
	move_timer = teleport_period;
	skills = {
		{fault_cooldown, 2, [this] { segmentation_fault(); }},
		{leak_cooldown, 4, [this] { memory_leak(); }},
	};
}

void
SegfaultBoss::take_damage(double dmg) {
	Boss::take_damage(phase == 1 ? dmg * SegfaultSetting::phase_one_defense : dmg);
}

double
SegfaultBoss::light_radius() const {
	return SegfaultSetting::light_radius[phase - 1];
}

void
SegfaultBoss::move() {
	using namespace SegfaultSetting;
	if(phase == 1) {
		if(tick(move_timer, wander_period)) move_target = home.moved(rand_real(0, 2 * PI), wander_dist);
		walk_to(move_target, phase_one_speed, true);
		return;
	}
	// Clamped because the boss is bigger than the player and would end up inside a wall.
	if(tick(move_timer, teleport_period))
		set_center(DataCenter::get_instance()->level->room().clamp(known_position(), stats.radius + 1));
	walk_to(known_position(), phase_two_speed, true);
}

void
SegfaultBoss::attack() {
	using namespace SegfaultSetting;
	DataCenter *DC = DataCenter::get_instance();
	if(phase == 1 && tick(relight_timer, relight_period)) DC->level->relight_all();
	if(loop_timer > 0) {
		loop_timer -= DC->dt();
		if(tick(loop_shot_timer, loop_shot_period)) {
			loop_angle += loop_turn;
			shoot(loop_angle, bullet_speed, bullet_dmg);
		}
	}
}

// The blocks fall outwards: circles that grow with distance approximate a fan.
void
SegfaultBoss::stack_overflow() {
	using namespace SegfaultSetting;
	double angle = Point::angle(center(), known_position());
	for(int i = 1; i <= 3; ++i)
		DataCenter::get_instance()->area_attacks.push_back(std::make_unique<AreaAttack>(
			center().moved(angle, 2 * i * Level::TILE), (0.6 + 0.5 * i) * Level::TILE, stack_warn, stack_dmg));
}

void
SegfaultBoss::infinite_loop() {
	loop_timer = SegfaultSetting::loop_time;
}

void
SegfaultBoss::global_illumination() {
	for(auto &lamp : DataCenter::get_instance()->level->lamps) lamp->force_on(SegfaultSetting::illumination_time);
}

void
SegfaultBoss::segmentation_fault() {
	using namespace SegfaultSetting;
	DataCenter *DC = DataCenter::get_instance();
	for(int i = 0; i < fault_tiles; ++i)
		DC->area_attacks.push_back(std::make_unique<AreaAttack>(DC->level->random_floor(0), fault_radius, fault_warn, fault_dmg));
}

void
SegfaultBoss::memory_leak() {
	summon(EnemyType::ZOMBIE_STUDENT, leak_count);
	leak_count = std::min(leak_count + 1, SegfaultSetting::leak_max);
}

void
SegfaultBoss::core_dump() {
	core_dumped = true;
	shoot_ring(SegfaultSetting::dump_bullets, SegfaultSetting::bullet_speed, SegfaultSetting::bullet_dmg);
}
