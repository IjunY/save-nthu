#ifndef MOTH_H_INCLUDED
#define MOTH_H_INCLUDED

#include "Enemy.h"

class Moth : public Enemy
{
public:
	Moth(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	Point wander_target;
	double wander_timer = 0;
};

#endif
