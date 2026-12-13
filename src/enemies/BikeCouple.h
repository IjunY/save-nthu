#ifndef BIKECOUPLE_H_INCLUDED
#define BIKECOUPLE_H_INCLUDED

#include "Enemy.h"

class BikeCouple : public Enemy
{
public:
	BikeCouple(const Point &p);
protected:
	void move() override;
	void attack() override;
private:
	enum class STATE {
		RIDE,   // -> WINDUP when the player is close
		WINDUP, // -> CHARGE
		CHARGE, // -> REST
		REST    // -> RIDE
	};
	void change_state(STATE next, double time);
	STATE state = STATE::RIDE;
	double state_timer = 0;
	double charge_angle = 0;
};

#endif
