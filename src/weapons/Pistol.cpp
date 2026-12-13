#include "Pistol.h"
#include "Bullet.h"
#include "../data/DataCenter.h"
#include "../data/SoundCenter.h"
#include "../world/Level.h"

namespace PistolSetting {
	constexpr Weapon::Stats stats = {"Stapler Pistol", 0.25, -1, 0, 1.5 * Level::TILE, true};
	constexpr int dmg = 10;
	constexpr double speed = 14 * Level::TILE;
	constexpr double range = 14 * Level::TILE;
	constexpr char sound_path[] = "./assets/sound/Arrow.wav";
}

Pistol::Pistol() : Weapon{PistolSetting::stats} {}

void
Pistol::fire(const Point &from, double angle) {
	using namespace PistolSetting;
	DataCenter::get_instance()->bullets.push_back(
		std::make_unique<Bullet>(from, angle, speed, range, dmg, true, al_map_rgb(220, 225, 235)));
	SoundCenter::get_instance()->play(sound_path);
}
