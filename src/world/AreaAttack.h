#ifndef AREAATTACK_H_INCLUDED
#define AREAATTACK_H_INCLUDED

#include "../Object.h"

// A circle that flashes as a warning and then hurts the player once if they are still inside.
class AreaAttack : public Object
{
public:
	AreaAttack(const Point &p, double radius, double warn_time, int dmg);
	void update();
	void draw() override;
private:
	double timer;
	int dmg;
	bool landed = false;
};

#endif
