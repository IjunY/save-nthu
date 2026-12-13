#include "Boss.h"
#include "../data/DataCenter.h"
#include "../world/Level.h"

void
Boss::update() {
	move();
	attack();
	for(Skill &skill : skills)
		if(tick(skill.timer, skill.cooldown)) skill.cast();
}

void
Boss::summon(EnemyType type, int count) {
	DataCenter *DC = DataCenter::get_instance();
	for(int i = 0; i < count; ++i)
		DC->enemies.push_back(Enemy::create(type, DC->level->random_floor(3 * Level::TILE)));
}
