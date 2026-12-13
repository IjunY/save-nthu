#ifndef NESSIEBOSS_H_INCLUDED
#define NESSIEBOSS_H_INCLUDED

#include "Boss.h"

// The body stays in the lake. The object itself is the tentacle that is currently out of the water.
class NessieBoss : public Boss
{
public:
	NessieBoss(const Point &p);
	void take_damage(double dmg) override;
	bool is_hittable() const override { return hidden_timer <= 0; }
	void draw() override;
protected:
	void move() override;
	void attack() override;
private:
	void submerge(double time);
	void emerge();
	void sweep();
	void mist();
	double tentacle_HP;
	double stay_timer;
	double slam_timer;
	double hidden_timer = 0;
};

#endif
