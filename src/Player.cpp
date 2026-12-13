#include "Player.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/LightCenter.h"
#include "data/PixelCanvas.h"
#include "data/SoundCenter.h"
#include "weapons/ChalkShotgun.h"
#include "weapons/Grenade.h"
#include "weapons/LaserPointer.h"
#include "weapons/Pistol.h"
#include "world/Level.h"
#include "world/OilPuddle.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_primitives.h>

namespace PlayerSetting {
	constexpr char sprite_path[] = "./assets/image/character/player.png";
	constexpr double radius = 16;
	constexpr double speed = 4 * Level::TILE;
	constexpr double invincible_time = 1;
	constexpr double dash_distance = 3 * Level::TILE;
	constexpr double dash_cooldown = 3;
	constexpr int grenades = 2;
	constexpr double glow_time = 0.5;
	// Fraction of the speed difference that is corrected per frame on oil.
	constexpr double oil_grip = 0.04;
	constexpr double oil_dmg_period = 2;
	constexpr int oil_dmg = 1;
	constexpr double alert_cooldown = 3;
	constexpr char alert_sound_path[] = "./assets/sound/growl.wav";
}

Player::Player(const Point &p) :
	HP{MAX_CELLS * HP_PER_CELL}, grenades{PlayerSetting::grenades}, last_seen{p}, sprite{PlayerSetting::sprite_path}
{
	shape.reset(new Circle{p.x, p.y, PlayerSetting::radius});
	weapons.push_back(std::make_unique<Pistol>());
	weapons.push_back(std::make_unique<ChalkShotgun>());
	weapons.push_back(std::make_unique<LaserPointer>());
}

Player::~Player() {}

void
Player::update() {
	double dt = DataCenter::get_instance()->dt();
	for(double *timer : {&glow_timer, &invincible_timer, &dash_cooldown, &alert_cooldown})
		*timer = std::max(0.0, *timer - dt);
	update_movement();
	update_weapon();
	update_oil_damage();
	update_stealth();
	sprite.track(center(), dt);
	sprite.face(Point::angle(center(), DataCenter::get_instance()->mouse_world()));
}

void
Player::update_movement() {
	DataCenter *DC = DataCenter::get_instance();
	Point dir{
		static_cast<double>(DC->key_state[ALLEGRO_KEY_D] - DC->key_state[ALLEGRO_KEY_A]),
		static_cast<double>(DC->key_state[ALLEGRO_KEY_S] - DC->key_state[ALLEGRO_KEY_W])};
	bool moving = dir.x != 0 || dir.y != 0;
	double angle = moving ? Point::angle(Point{}, dir) : Point::angle(center(), DC->mouse_world());
	Point target = moving ? Point{}.moved(angle, PlayerSetting::speed) : Point{};

	on_puddle = std::any_of(DC->oil_puddles.begin(), DC->oil_puddles.end(),
		[this](auto &puddle) { return puddle->shape->overlap(center()); });
	double grip = (on_puddle || DC->level->is_oil(center())) ? PlayerSetting::oil_grip : 1;
	velocity.x += (target.x - velocity.x) * grip;
	velocity.y += (target.y - velocity.y) * grip;
	DC->level->move(*this, velocity.x * DC->dt(), velocity.y * DC->dt());

	if((DC->key_pressed(ALLEGRO_KEY_LSHIFT) || DC->key_pressed(ALLEGRO_KEY_RSHIFT)) && dash_cooldown <= 0) {
		Point d = Point{}.moved(angle, PlayerSetting::dash_distance);
		DC->level->move(*this, d.x, d.y);
		dash_cooldown = PlayerSetting::dash_cooldown;
	}
}

void
Player::update_weapon() {
	DataCenter *DC = DataCenter::get_instance();
	if(DC->key_pressed(ALLEGRO_KEY_Q)) weapon_id = (weapon_id + 1) % weapons.size();
	if(DC->key_pressed(ALLEGRO_KEY_F) && grenades > 0) {
		--grenades;
		DC->grenades.push_back(std::make_unique<Grenade>(center(), DC->mouse_world()));
	}
	// Every weapon updates so that cooldowns keep running, but only the current one can fire.
	for(size_t i = 0; i < weapons.size(); ++i)
		weapons[i]->update(center(), DC->mouse_world(), i == weapon_id && DC->mouse_state[1]);
}

void
Player::update_oil_damage() {
	if(!on_puddle) {
		oil_timer = 0;
		return;
	}
	oil_timer += DataCenter::get_instance()->dt();
	if(oil_timer >= PlayerSetting::oil_dmg_period) {
		oil_timer = 0;
		hurt(PlayerSetting::oil_dmg);
	}
}

void
Player::update_stealth() {
	bool was_hidden = hidden;
	hidden = glow_timer <= 0 && !LightCenter::get_instance()->is_lit(center());
	if(hidden) return;
	last_seen = center();
	if(was_hidden && alert_cooldown <= 0) {
		SoundCenter::get_instance()->play(PlayerSetting::alert_sound_path);
		alert_cooldown = PlayerSetting::alert_cooldown;
	}
}

void
Player::hurt(int dmg) {
	if(invincible_timer > 0) return;
	HP = std::max(0, HP - dmg);
	invincible_timer = PlayerSetting::invincible_time;
	debug_log("<Player> HP: %d half cells\n", HP);
}

void
Player::expose(double radius) {
	glow_timer = PlayerSetting::glow_time;
	glow_radius = radius;
}

double
Player::dash_ready() const {
	return 1 - dash_cooldown / PlayerSetting::dash_cooldown;
}

bool
Player::is_blinking() const {
	return std::fmod(invincible_timer, 0.2) > 0.1;
}

void
Player::draw_hidden() const {
	if(hidden && !is_blinking()) sprite.draw(center(), PlayerSetting::radius, al_premul_rgba(150, 180, 255, 120));
}

void
Player::draw() {
	if(is_blinking()) return;
	double angle = Point::angle(center(), DataCenter::get_instance()->mouse_world());
	Point hand = PixelCanvas::snap(center());
	Point muzzle = hand.moved(angle, 24);
	ALLEGRO_COLOR tint = al_map_rgb(255, 255, 255);
	// The weapon is behind the body when aiming up.
	bool behind = std::sin(angle) < -0.5;
	if(!behind) sprite.draw(center(), PlayerSetting::radius, tint);
	al_draw_line(hand.x, hand.y, muzzle.x, muzzle.y, al_map_rgb(24, 20, 37), 2 * PixelCanvas::SCALE);
	if(behind) sprite.draw(center(), PlayerSetting::radius, tint);
}
