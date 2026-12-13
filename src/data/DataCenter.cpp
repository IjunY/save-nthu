#include "DataCenter.h"
#include "../Player.h"
#include "../enemies/Enemy.h"
#include "../weapons/Bullet.h"
#include "../weapons/Grenade.h"
#include "../weapons/Weapon.h"
#include "../world/AreaAttack.h"
#include "../world/Level.h"
#include "../world/OilPuddle.h"
#include <algorithm>
#include <cstring>
#include <fstream>

namespace DataSetting {
	constexpr double FPS = 60;
	constexpr int window_width = 1280;
	constexpr int window_height = 720;
	constexpr char save_path[] = "./save.txt";
}

DataCenter::DataCenter() :
	FPS{DataSetting::FPS},
	window_width{DataSetting::window_width}, window_height{DataSetting::window_height},
	cleared_zones{0}, music_volume{0.5}, sfx_volume{0.5}, fullscreen{false},
	zone{1}, zone_won{false}
{
	memset(key_state, false, sizeof(key_state));
	memset(prev_key_state, false, sizeof(prev_key_state));
	memset(mouse_state, false, sizeof(mouse_state));
	memset(prev_mouse_state, false, sizeof(prev_mouse_state));
}

DataCenter::~DataCenter() {}

void
DataCenter::load_save() {
	std::ifstream file(DataSetting::save_path);
	int zones;
	double music, sfx;
	bool full;
	if(!(file >> zones >> music >> sfx >> full)) return;
	cleared_zones = std::clamp(zones, 0, Level::ZONE_COUNT);
	music_volume = std::clamp(music, 0.0, 1.0);
	sfx_volume = std::clamp(sfx, 0.0, 1.0);
	fullscreen = full;
}

void
DataCenter::write_save() const {
	std::ofstream file(DataSetting::save_path);
	file << cleared_zones << ' ' << music_volume << ' ' << sfx_volume << ' ' << fullscreen << '\n';
}

void
DataCenter::start_battle(int zone) {
	this->zone = zone;
	zone_won = false;
	enemies.clear();
	bullets.clear();
	grenades.clear();
	area_attacks.clear();
	oil_puddles.clear();
	level = std::make_unique<Level>();
	level->load(zone);
	player = std::make_unique<Player>(level->player_start);
}
