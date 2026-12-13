#ifndef TA_H_INCLUDED
#define TA_H_INCLUDED

#include "Enemy.h"

class TA : public Enemy
{
public:
	TA(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	double shoot_timer;
};

#endif
