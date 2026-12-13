#ifndef BULLET_H_INCLUDED
#define BULLET_H_INCLUDED

#include <allegro5/color.h>
#include "../Object.h"

class Bullet : public Object
{
public:
	Bullet(const Point &p, double angle, double speed, double fly_dist, int dmg, bool from_player, ALLEGRO_COLOR color);
	void update();
	void draw() override;
	// Enemy HP for player bullets, half cells for enemy bullets.
	const int dmg;
	const bool from_player;
private:
	double vx, vy;
	double fly_dist;
	ALLEGRO_COLOR color;
};

#endif
