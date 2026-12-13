#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include <memory>
#include <vector>
#include "Object.h"
#include "Sprite.h"
#include "shapes/Circle.h"

class Weapon;

class Player : public Object
{
public:
	// HP is counted in half cells, because some attacks only take half a cell.
	static constexpr int HP_PER_CELL = 2;
	static constexpr int MAX_CELLS = 6;
public:
	Player(const Point &p);
	~Player();
	void update();
	void draw() override;
	// Faint copy above the darkness, so that the person playing never loses sight of a hidden player.
	void draw_hidden() const;
	void hurt(int dmg);
	// Firing makes the player glow, which breaks stealth even in the shadows.
	void expose(double radius);
	bool is_hidden() const { return hidden; }
	// Timers stop when a battle ends, which could freeze the blinking while the player is invisible.
	void clear_effects() { invincible_timer = glow_timer = 0; }
	const Weapon &weapon() const { return *weapons[weapon_id]; }
	double dash_ready() const;
	int HP;
	int grenades;
	double glow_timer = 0;
	double glow_radius = 0;
	// Where enemies believe the player is while the player is hidden.
	Point last_seen;
private:
	bool is_blinking() const;
	void update_movement();
	void update_weapon();
	void update_oil_damage();
	void update_stealth();
	std::vector<std::unique_ptr<Weapon>> weapons;
	size_t weapon_id = 0;
	Sprite sprite;
	Point velocity;
	bool hidden = false;
	bool on_puddle = false;
	double invincible_timer = 0;
	double dash_cooldown = 0;
	double oil_timer = 0;
	double alert_cooldown = 0;
};

#endif
