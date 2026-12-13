#ifndef BREAKER_H_INCLUDED
#define BREAKER_H_INCLUDED

#include "../Object.h"

class Breaker : public Object
{
public:
	Breaker(const Point &p);
	void update();
	void draw() override;
	void draw_prompt() const;
	bool is_repaired() const { return progress >= 1; }
private:
	bool in_reach() const;
	double progress = 0;
	double spawn_timer = 0;
};

#endif
