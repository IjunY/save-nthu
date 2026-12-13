#ifndef GRENADE_H_INCLUDED
#define GRENADE_H_INCLUDED

#include "../Object.h"

// Puts out every lamp around the landing point for a while.
class Grenade : public Object
{
public:
	Grenade(const Point &from, const Point &target);
	void update();
	void draw() override;
private:
	double angle;
	double fly_dist;
};

#endif
