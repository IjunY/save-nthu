#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <array>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "../Object.h"
#include "../shapes/Rectangle.h"
#include "Breaker.h"
#include "Lamp.h"

enum class EnemyType;

enum class Objective {
	REPAIR, // repair every breaker
	HOLD,   // repair every breaker, then survive
	BOSS
};

enum class Hazard {
	NONE, COLLAPSE, QUIET, FOG
};

struct Room {
	enum class STATE {
		IDLE,   // -> ACTIVE when the player is fully inside
		ACTIVE, // -> CLEARED when all enemies are dead; doors are locked
		CLEARED
	};
	std::string name;
	int x, y, w, h; // in tiles
	STATE state = STATE::IDLE;
	std::vector<std::pair<EnemyType, Point>> spawns;
	Rectangle interior() const;
	// Moves p to the nearest point that is at least margin away from the room's walls.
	Point clamp(const Point &p, double margin) const;
};

/**
 * A zone is loaded from assets/level/ZONE<n>.txt:
 *
 *     objective repair|hold|boss
 *     hazard none|collapse|quiet|fog
 *     room <name>
 *     <rows of tiles>
 *     room <name>
 *     ...
 *
 * Rooms are joined from left to right. The doors on the right side of a room are connected by a
 * corridor to the doors on the left side of the next one, so each room can be edited on its own.
 *
 *     # wall    C cover   ~ water   o oil floor   . floor   D door
 *     L lamp    F flickering screen   B breaker   P player start
 *     1 TA   2 DeadlineGhost   3 Moth   4 WeedGhost   5 CafeteriaLady
 *     6 BikeCouple   7 ZombieStudent   N NessieBoss   S SegfaultBoss
 */
class Level
{
public:
	static constexpr double TILE = 48;
	static constexpr int ZONE_COUNT = 6;
	static constexpr std::array<const char*, ZONE_COUNT> zone_names = {
		"Dormitory", "Auditorium", "Food Court", "Macronix Library", "Chenggong Lake", "Delta Hall"
	};
public:
	void load(int zone);
	void update();
	void draw() const;
	bool is_complete() const;
	std::string objective_text() const;
public: // terrain queries
	// Moves an object and slides it along obstacles. Flying objects only collide with walls and doors.
	void move(Object &obj, double dx, double dy, bool flying = false) const;
	// Distance until a ray hits something that blocks light and bullets, at most max_dist.
	// With wall_depth, the ray continues that far into the obstacle so that its surface gets lit.
	double cast_ray(const Point &from, double angle, double max_dist, double wall_depth = 0) const;
	bool blocks_bullet(const Point &p) const;
	bool is_oil(const Point &p) const;
	std::vector<Point> shore_tiles() const;
	// Random floor tile of the current room, at least min_dist away from the player if possible.
	Point random_floor(double min_dist) const;
	const Room &room() const { return rooms[current_room]; }
public:
	void spawn_reinforcement();
	void relight_all();
public:
	Objective objective;
	Hazard hazard;
	Point player_start;
	std::vector<Room> rooms;
	std::vector<std::unique_ptr<Lamp>> lamps;
	std::vector<std::unique_ptr<Breaker>> breakers;
	bool boss_defeated = false;
private:
	char tile_at(int x, int y) const;
	bool is_locked() const;
	bool blocks_light(int x, int y) const;
	bool blocks_move(int x, int y, bool flying) const;
	bool collides(const Shape &s, bool flying) const;
	bool all_repaired() const;
	void activate(Room &room);
	void update_hazard();
private:
	std::vector<std::string> grid;
	std::string tileset;
	std::vector<EnemyType> reinforcements;
	size_t current_room = 0;
	double hold_timer;
	double hold_spawn_timer = 0;
	double hazard_timer = 0;
};

#endif
