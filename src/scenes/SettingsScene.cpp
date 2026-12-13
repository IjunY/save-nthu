#include "SettingsScene.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include <algorithm>
#include <cmath>

namespace SettingsSetting {
	constexpr double volume_step = 0.1;
	constexpr const char *controls[][2] = {
		{"WASD", "move"}, {"Mouse", "aim / left click to fire"}, {"Q", "switch weapon"}, {"E", "hold to repair a breaker"},
		{"Shift", "dash"}, {"F", "throw a lights-out grenade"}, {"Esc", "pause"}
	};
}

SettingsScene::SettingsScene() :
	music_down{600, 170, 48, 48, "-"}, music_up{800, 170, 48, 48, "+"},
	sfx_down{600, 240, 48, 48, "-"}, sfx_up{800, 240, 48, 48, "+"},
	fullscreen{700, 310, 248, 48, ""}, back{120, 60, 160, 48, "Back"} {}

SceneType
SettingsScene::update() {
	DataCenter *DC = DataCenter::get_instance();
	auto change = [](double &volume, double delta) { volume = std::clamp(volume + delta, 0.0, 1.0); };
	if(music_down.is_clicked()) change(DC->music_volume, -SettingsSetting::volume_step);
	if(music_up.is_clicked()) change(DC->music_volume, SettingsSetting::volume_step);
	if(sfx_down.is_clicked()) change(DC->sfx_volume, -SettingsSetting::volume_step);
	if(sfx_up.is_clicked()) change(DC->sfx_volume, SettingsSetting::volume_step);
	if(fullscreen.is_clicked()) DC->fullscreen = !DC->fullscreen;
	if(back.is_clicked() || DC->key_pressed(ALLEGRO_KEY_ESCAPE)) {
		DC->write_save();
		return SceneType::MENU;
	}
	return SceneType::SETTINGS;
}

void
SettingsScene::draw() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
	ALLEGRO_FONT *font = FC->cubic[FontSize::MEDIUM];
	al_clear_to_color(al_map_rgb(24, 20, 37));
	al_draw_text(FC->cubic[FontSize::LARGE], white, 640, 40, ALLEGRO_ALIGN_CENTRE, "Settings");
	al_draw_text(font, white, 360, 157, ALLEGRO_ALIGN_LEFT, "Music");
	al_draw_text(font, white, 360, 227, ALLEGRO_ALIGN_LEFT, "Sound effects");
	al_draw_text(font, white, 360, 297, ALLEGRO_ALIGN_LEFT, "Fullscreen");
	al_draw_textf(font, white, 700, 157, ALLEGRO_ALIGN_CENTRE, "%d%%", static_cast<int>(std::lround(DC->music_volume * 100)));
	al_draw_textf(font, white, 700, 227, ALLEGRO_ALIGN_CENTRE, "%d%%", static_cast<int>(std::lround(DC->sfx_volume * 100)));
	fullscreen.label = DC->fullscreen ? "On" : "Off";
	for(const Button *button : {&music_down, &music_up, &sfx_down, &sfx_up, &fullscreen, &back}) button->draw();
	double y = 400;
	for(auto &[key, action] : SettingsSetting::controls) {
		al_draw_text(font, al_map_rgb(254, 231, 97), 360, y, ALLEGRO_ALIGN_LEFT, key);
		al_draw_text(font, al_map_rgb(192, 203, 220), 480, y, ALLEGRO_ALIGN_LEFT, action);
		y += 36;
	}
}
