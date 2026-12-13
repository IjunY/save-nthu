#ifndef ZOMBIESTUDENT_H_INCLUDED
#define ZOMBIESTUDENT_H_INCLUDED

#include "Enemy.h"

class ZombieStudent : public Enemy
{
public:
	ZombieStudent(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	Point wander_target;
	double wander_timer = 0;
	double shoot_timer;
};

#endif
