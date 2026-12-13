#ifndef SEGFAULTBOSS_H_INCLUDED
#define SEGFAULTBOSS_H_INCLUDED

#include "Boss.h"

class SegfaultBoss : public Boss
{
public:
	SegfaultBoss(const Point &p);
	void update() override;
	void take_damage(double dmg) override;
	double light_radius() const override;
protected:
	void move() override;
	void attack() override;
private:
	void enter_phase_two();
	// phase 1
	void stack_overflow();
	void infinite_loop();
	void global_illumination();
	// phase 2
	void segmentation_fault();
	void memory_leak();
	void core_dump();
	int phase = 1;
	Point home;
	Point move_target;
	double move_timer = 0;
	double relight_timer;
	double loop_timer = 0;
	double loop_shot_timer = 0;
	double loop_angle = 0;
	int leak_count;
	bool core_dumped = false;
};

#endif
