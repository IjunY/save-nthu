#ifndef DATACENTER_H_INCLUDED
#define DATACENTER_H_INCLUDED

#include <memory>
#include <vector>
#include <allegro5/keycodes.h>
#include "../shapes/Point.h"

class Player;
class Level;
class Enemy;
class Bullet;
class Grenade;
class AreaAttack;
class OilPuddle;

class DataCenter
{
public:
	static constexpr int MOUSE_BUTTON_MAX = 16;
	static DataCenter *get_instance() {
		static DataCenter DC;
		return &DC;
	}
	~DataCenter();
	bool key_pressed(int key) const { return key_state[key] && !prev_key_state[key]; }
	bool mouse_pressed(int button) const { return mouse_state[button] && !prev_mouse_state[button]; }
	Point mouse_world() const { return Point{mouse.x + camera.x, mouse.y + camera.y}; }
	double dt() const { return 1.0 / FPS; }
public:
	double FPS;
	// Logical resolution. Game scales it to the real display size.
	int window_width, window_height;
	bool key_state[ALLEGRO_KEY_MAX];
	bool prev_key_state[ALLEGRO_KEY_MAX];
	Point mouse;
	bool mouse_state[MOUSE_BUTTON_MAX];
	bool prev_mouse_state[MOUSE_BUTTON_MAX];
public: // progress and settings, kept in the save file
	int cleared_zones;
	double music_volume, sfx_volume;
	bool fullscreen;
	void load_save();
	void write_save() const;
public: // state of the current battle
	void start_battle(int zone);
	int zone;
	bool zone_won;
	bool retry = false; // retrying a lost zone skips its intro
	Point camera;
	std::unique_ptr<Player> player;
	std::unique_ptr<Level> level;
	std::vector<std::unique_ptr<Enemy>> enemies;
	std::vector<std::unique_ptr<Bullet>> bullets;
	std::vector<std::unique_ptr<Grenade>> grenades;
	std::vector<std::unique_ptr<AreaAttack>> area_attacks;
	std::vector<std::unique_ptr<OilPuddle>> oil_puddles;
private:
	DataCenter();
};

#endif
