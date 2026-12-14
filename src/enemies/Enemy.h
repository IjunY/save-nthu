#ifndef ENEMY_H_INCLUDED
#define ENEMY_H_INCLUDED

#include <memory>
#include "../Object.h"
#include "../Sprite.h"

// The order must match enemy_symbols in Level.cpp.
enum class EnemyType {
	TA, DEADLINE_GHOST, MOTH, WEED_GHOST, CAFETERIA_LADY, BIKE_COUPLE, ZOMBIE_STUDENT,
	NESSIE, SEGFAULT
};

class Enemy : public Object
{
public:
	struct Stats {
		const char *sprite; // file name in assets/image/character
		bool hovers;        // keeps animating while standing still
		double HP;
		double speed;       // tiles per second
		double radius;
	};
	static std::unique_ptr<Enemy> create(EnemyType type, const Point &p);
	static std::string sprite_path(const std::string &name);
public:
	Enemy(const Point &p, const Stats &stats);
	virtual void update();
	void animate();
	void draw() override;
	virtual void take_damage(double dmg);
	void hear(const Point &source);
	virtual bool is_boss() const { return false; }
	virtual bool is_hittable() const { return true; }
	// In pixels. Enemies with a positive radius light up the area around them.
	virtual double light_radius() const { return 0; }
	const Stats stats;
	double HP;
protected:
	virtual void move() = 0;
	virtual void attack() = 0;
protected:
	// The player's position, or the last seen position while the player is hidden.
	Point known_position() const;
	// Like known_position(), but with random error while the player is hidden. Use it for ranged attacks.
	Point aim_position() const;
	// Finds a way around walls and covers.
	void walk_to(const Point &target, double speed, bool flying = false);
	void walk_straight(double angle, double speed);
	void shoot(double angle, double speed, int dmg);
	void shoot_ring(int count, double speed, int dmg, double offset = 0);
	bool touches_player() const;
	// Counts a timer down. Returns true and restarts it once per period.
	bool tick(double &timer, double period) const;
	bool hears_everywhere = false;
	Sprite sprite;
private:
	Point noise;
	double noise_timer = 0;
};

#endif
