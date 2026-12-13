#ifndef BOSS_H_INCLUDED
#define BOSS_H_INCLUDED

#include <functional>
#include <vector>
#include "Enemy.h"

// A boss is an enemy with a list of skills that are cast whenever their cooldown ends.
class Boss : public Enemy
{
public:
	Boss(const Point &p, const Stats &stats, const char *name) : Enemy{p, stats}, name{name} {}
	void update() override;
	bool is_boss() const override { return true; }
	const char *const name;
protected:
	struct Skill {
		double cooldown;
		double timer; // time until the next cast
		std::function<void()> cast;
	};
	void summon(EnemyType type, int count);
	std::vector<Skill> skills;
};

#endif
