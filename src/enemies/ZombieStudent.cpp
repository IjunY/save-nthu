#include "ZombieStudent.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../world/Level.h"

namespace ZombieStudentSetting {
	constexpr double wander_period = 2;
	constexpr double shoot_period = 2;
	constexpr double bullet_speed = 5;
	constexpr int dmg = 1;
}

ZombieStudent::ZombieStudent(const Point &p) : Enemy{p, {"zombie_student", false, 20, 1.5, 16}}, wander_target{p} {
	shoot_timer = rand_real(0.5, ZombieStudentSetting::shoot_period);
}

void
ZombieStudent::move() {
	if(tick(wander_timer, ZombieStudentSetting::wander_period))
		wander_target = DataCenter::get_instance()->level->random_floor(0);
	walk_to(wander_target, stats.speed);
}

void
ZombieStudent::attack() {
	using namespace ZombieStudentSetting;
	if(tick(shoot_timer, shoot_period))
		shoot(Point::angle(center(), aim_position()), bullet_speed, dmg);
}
