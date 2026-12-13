#include "Weapon.h"
#include "../Player.h"
#include "../data/DataCenter.h"
#include "../enemies/Enemy.h"

void
Weapon::update(const Point &from, const Point &target, bool trigger) {
	DataCenter *DC = DataCenter::get_instance();
	if(cooldown > 0) cooldown -= DC->dt();
	if(!trigger || cooldown > 0) return;
	if(!is_infinite() && ammo < stats.ammo_cost) return;
	fire(from, Point::angle(from, target));
	if(!is_infinite()) ammo -= stats.ammo_cost;
	cooldown = stats.fire_interval;
	DC->player->expose(stats.glow_radius);
	if(stats.loud)
		for(auto &enemy : DC->enemies) enemy->hear(from);
}
