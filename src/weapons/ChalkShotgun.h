#ifndef CHALKSHOTGUN_H_INCLUDED
#define CHALKSHOTGUN_H_INCLUDED

#include "Weapon.h"

class ChalkShotgun : public Weapon
{
public:
	ChalkShotgun();
protected:
	void fire(const Point &from, double angle) override;
};

#endif
