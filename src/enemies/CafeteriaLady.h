#ifndef CAFETERIALADY_H_INCLUDED
#define CAFETERIALADY_H_INCLUDED

#include "Enemy.h"

class CafeteriaLady : public Enemy
{
public:
	CafeteriaLady(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	double oil_timer = 0;
	double grab_timer = 0;
};

#endif
