#ifndef LASERPOINTER_H_INCLUDED
#define LASERPOINTER_H_INCLUDED

#include "Weapon.h"

class LaserPointer : public Weapon
{
public:
	LaserPointer();
	void update(const Point &from, const Point &target, bool trigger) override;
	void draw() const override;
protected:
	void fire(const Point &from, double angle) override;
private:
	bool firing = false;
	Point beam_start, beam_end;
};

#endif
