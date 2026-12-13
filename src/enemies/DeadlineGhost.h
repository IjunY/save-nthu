#ifndef DEADLINEGHOST_H_INCLUDED
#define DEADLINEGHOST_H_INCLUDED

#include "Enemy.h"

class DeadlineGhost : public Enemy
{
public:
	DeadlineGhost(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	double ring_timer;
	int orbit_dir;
};

#endif
