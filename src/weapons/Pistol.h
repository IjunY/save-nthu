#ifndef PISTOL_H_INCLUDED
#define PISTOL_H_INCLUDED

#include "Weapon.h"

class Pistol : public Weapon
{
public:
	Pistol();
protected:
	void fire(const Point &from, double angle) override;
};

#endif
