#include "OperationCenter.h"
#include "DataCenter.h"
#include "../Player.h"
#include "../enemies/Enemy.h"
#include "../weapons/Bullet.h"
#include "../weapons/Grenade.h"
#include "../weapons/Weapon.h"
#include "../world/AreaAttack.h"
#include "../world/Breaker.h"
#include "../world/Lamp.h"
#include "../world/Level.h"
#include "../world/OilPuddle.h"
#include <algorithm>

template<typename T>
static void remove_dead(std::vector<std::unique_ptr<T>> &v) {
	v.erase(std::remove_if(v.begin(), v.end(), [](const std::unique_ptr<T> &o) { return !o->alive; }), v.end());
}

void
OperationCenter::update() {
	DataCenter *DC = DataCenter::get_instance();
	DC->player->update();
	DC->level->update();
	_update_enemies();
	_update_bullets();
	_update_bullet_hits();
	_update_hazards();
	_remove_dead();
}

void
OperationCenter::_update_enemies() {
	std::vector<std::unique_ptr<Enemy>> &enemies = DataCenter::get_instance()->enemies;
	// Bosses summon enemies while updating, which may reallocate the vector. Do not use iterators here.
	for(size_t i = 0; i < enemies.size(); ++i) {
		if(!enemies[i]->alive) continue;
		enemies[i]->update();
		enemies[i]->animate();
	}
}

void
OperationCenter::_update_bullets() {
	DataCenter *DC = DataCenter::get_instance();
	for(auto &bullet : DC->bullets) bullet->update();
	for(auto &grenade : DC->grenades) grenade->update();
}

void
OperationCenter::_update_bullet_hits() {
	DataCenter *DC = DataCenter::get_instance();
	for(auto &bullet : DC->bullets) {
		if(!bullet->alive) continue;
		if(!bullet->from_player) {
			if(bullet->shape->overlap(*DC->player->shape)) {
				DC->player->hurt(bullet->dmg);
				bullet->alive = false;
			}
			continue;
		}
		for(auto &enemy : DC->enemies) {
			if(!enemy->alive || !enemy->is_hittable() || !bullet->shape->overlap(*enemy->shape)) continue;
			enemy->take_damage(bullet->dmg);
			bullet->alive = false;
			break;
		}
		if(!bullet->alive) continue;
		for(auto &lamp : DC->level->lamps) {
			if(!lamp->is_on() || !bullet->shape->overlap(*lamp->shape)) continue;
			lamp->extinguish();
			bullet->alive = false;
			break;
		}
	}
}

void
OperationCenter::_update_hazards() {
	DataCenter *DC = DataCenter::get_instance();
	for(auto &attack : DC->area_attacks) attack->update();
	for(auto &puddle : DC->oil_puddles) puddle->update();
}

void
OperationCenter::_remove_dead() {
	DataCenter *DC = DataCenter::get_instance();
	for(auto &enemy : DC->enemies)
		if(!enemy->alive && enemy->is_boss()) DC->level->boss_defeated = true;
	remove_dead(DC->enemies);
	remove_dead(DC->bullets);
	remove_dead(DC->grenades);
	remove_dead(DC->area_attacks);
	remove_dead(DC->oil_puddles);
}

void
OperationCenter::draw() {
	DataCenter *DC = DataCenter::get_instance();
	DC->level->draw();
	for(auto &puddle : DC->oil_puddles) puddle->draw();
	for(auto &breaker : DC->level->breakers) breaker->draw();
	for(auto &lamp : DC->level->lamps) lamp->draw();
	for(auto &enemy : DC->enemies) enemy->draw();
	DC->player->draw();
}

void
OperationCenter::draw_overlay() {
	DataCenter *DC = DataCenter::get_instance();
	for(auto &attack : DC->area_attacks) attack->draw();
	for(auto &bullet : DC->bullets) bullet->draw();
	for(auto &grenade : DC->grenades) grenade->draw();
	for(auto &breaker : DC->level->breakers) breaker->draw_prompt();
	DC->player->weapon().draw();
	DC->player->draw_hidden();
}
