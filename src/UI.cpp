#include "UI.h"
#include "Player.h"
#include "Sprite.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include "data/PixelCanvas.h"
#include "enemies/Boss.h"
#include "weapons/Weapon.h"
#include "world/Level.h"
#include <algorithm>
#include <string>
#include <allegro5/allegro_primitives.h>

void
UI::draw() const {
	draw_HP();
	draw_stealth();
	draw_objective();
	draw_weapon();
	draw_boss();
}

void
UI::draw_HP() const {
	constexpr int S = PixelCanvas::SCALE;
	constexpr double x = 24, y = 24, w = 24, h = 30, gap = S;
	constexpr double x2 = x + 2 * S + gap + Player::MAX_CELLS * (w + gap), y2 = y + 2 * (S + gap) + h;
	int HP = DataCenter::get_instance()->player->HP;
	ALLEGRO_COLOR frame = al_map_rgb(255, 255, 255);
	al_draw_filled_rectangle(x, y, x2, y2, frame);
	al_draw_filled_rectangle(x2, y + 4 * S, x2 + 2 * S, y2 - 4 * S, frame);
	al_draw_filled_rectangle(x + S, y + S, x2 - S, y2 - S, al_map_rgb(24, 20, 37));
	ALLEGRO_COLOR color = HP > Player::HP_PER_CELL * 2 ? al_map_rgb(99, 199, 77) : al_map_rgb(228, 59, 68);
	for(int i = 0; i < Player::MAX_CELLS; ++i) {
		int filled = std::clamp(HP - i * Player::HP_PER_CELL, 0, Player::HP_PER_CELL);
		double cx = x + S + gap + i * (w + gap);
		al_draw_filled_rectangle(cx, y + S + gap, cx + w * filled / Player::HP_PER_CELL, y + S + gap + h, color);
	}
}

void
UI::draw_stealth() const {
	bool hidden = DataCenter::get_instance()->player->is_hidden();
	Sprite::draw_cell("./assets/image/ui/eye.png", hidden ? 0 : 1, Point{48, 99}, PixelCanvas::SCALE);
	FontCenter::get_instance()->draw_outlined(FontSize::MEDIUM,
		hidden ? al_map_rgb(192, 203, 220) : al_map_rgb(254, 231, 97), 84, 87, ALLEGRO_ALIGN_LEFT, hidden ? "Hidden" : "Exposed");
}

void
UI::draw_objective() const {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	std::string zone_name = Level::zone_names[DC->zone - 1];
	FC->draw_outlined(FontSize::MEDIUM, al_map_rgb(255, 255, 255), 640, 24, ALLEGRO_ALIGN_CENTRE,
		zone_name + ": " + DC->level->objective_text());
	FC->draw_outlined(FontSize::MEDIUM, al_map_rgb(192, 203, 220), 640, 56, ALLEGRO_ALIGN_CENTRE, DC->level->room().name);
}

void
UI::draw_weapon() const {
	FontCenter *FC = FontCenter::get_instance();
	const Player &player = *DataCenter::get_instance()->player;
	const Weapon &weapon = player.weapon();
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
	std::string ammo = "INF";
	if(!weapon.is_infinite())
		ammo = std::to_string(static_cast<int>(weapon.get_ammo())) + "/" + std::to_string(static_cast<int>(weapon.stats.max_ammo));
	FC->draw_outlined(FontSize::MEDIUM, white, 1256, 612, ALLEGRO_ALIGN_RIGHT, weapon.stats.name);
	FC->draw_outlined(FontSize::MEDIUM, white, 1256, 642, ALLEGRO_ALIGN_RIGHT, ammo);
	FC->draw_outlined(FontSize::MEDIUM, al_map_rgb(44, 232, 245), 1256, 672, ALLEGRO_ALIGN_RIGHT,
		"[F] grenade x" + std::to_string(player.grenades));
	FC->draw_outlined(FontSize::MEDIUM, white, 24, 672, ALLEGRO_ALIGN_LEFT, "[Shift] dash");
	al_draw_filled_rectangle(183, 678, 291, 693, al_map_rgb(38, 43, 68));
	al_draw_filled_rectangle(186, 681, 186 + PixelCanvas::snap(102 * player.dash_ready()), 690, al_map_rgb(0, 153, 219));
}

void
UI::draw_boss() const {
	for(auto &enemy : DataCenter::get_instance()->enemies) {
		if(!enemy->is_boss()) continue;
		const Boss &boss = static_cast<const Boss&>(*enemy);
		double ratio = std::max(0.0, boss.HP / boss.stats.HP);
		al_draw_filled_rectangle(337, 657, 943, 684, al_map_rgb(255, 255, 255));
		al_draw_filled_rectangle(340, 660, 940, 681, al_map_rgb(24, 20, 37));
		al_draw_filled_rectangle(340, 660, 340 + PixelCanvas::snap(600 * ratio), 681, al_map_rgb(228, 59, 68));
		FontCenter::get_instance()->draw_outlined(FontSize::MEDIUM, al_map_rgb(255, 255, 255), 640, 624, ALLEGRO_ALIGN_CENTRE, boss.name);
	}
}
