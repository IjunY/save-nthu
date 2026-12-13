#ifndef WEEDGHOST_H_INCLUDED
#define WEEDGHOST_H_INCLUDED

#include "Enemy.h"

class WeedGhost : public Enemy
{
public:
	WeedGhost(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	double burst_timer;
	double leaf_timer = 0;
	int leaves_left = 0;
};

#endif
