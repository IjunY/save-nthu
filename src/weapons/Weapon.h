#ifndef WEAPON_H_INCLUDED
#define WEAPON_H_INCLUDED

#include "../shapes/Point.h"

class Weapon
{
public:
	struct Stats {
		const char *name;
		double fire_interval; // 0 fires every frame
		double max_ammo;      // negative for infinite
		double ammo_cost;     // per shot
		double glow_radius;
		bool loud;            // enemies can hear it
	};
public:
	Weapon(const Stats &stats) : stats{stats}, ammo{stats.max_ammo} {}
	virtual ~Weapon() {}
	virtual void update(const Point &from, const Point &target, bool trigger);
	virtual void draw() const {}
	bool is_infinite() const { return stats.max_ammo < 0; }
	double get_ammo() const { return ammo; }
	const Stats stats;
protected:
	virtual void fire(const Point &from, double angle) = 0;
private:
	double ammo;
	double cooldown = 0;
};

#endif
