#include "ChalkShotgun.h"
#include "Bullet.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/SoundCenter.h"
#include "../world/Level.h"

namespace ChalkShotgunSetting {
	constexpr int pellets = 5;
	// Ammo counts pellets, so 30 ammo is 6 shots.
	constexpr Weapon::Stats stats = {"Chalk Shotgun", 1, 30, pellets, 3 * Level::TILE, true};
	constexpr int dmg = 8;
	constexpr double spread = 40 * PI / 180;
	constexpr double speed = 12 * Level::TILE;
	constexpr double range = 5 * Level::TILE;
	constexpr char sound_path[] = "./assets/sound/Arrow.wav";
}

ChalkShotgun::ChalkShotgun() : Weapon{ChalkShotgunSetting::stats} {}

void
ChalkShotgun::fire(const Point &from, double angle) {
	using namespace ChalkShotgunSetting;
	for(int i = 0; i < pellets; ++i) {
		double a = angle + spread * (static_cast<double>(i) / (pellets - 1) - 0.5);
		DataCenter::get_instance()->bullets.push_back(
			std::make_unique<Bullet>(from, a, speed, range, dmg, true, al_map_rgb(255, 250, 225)));
	}
	SoundCenter::get_instance()->play(sound_path);
}
