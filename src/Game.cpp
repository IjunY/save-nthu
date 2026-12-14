#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include "data/ImageCenter.h"
#include "data/LightCenter.h"
#include "data/PixelCanvas.h"
#include "data/SoundCenter.h"
#include "world/Level.h"
#include <algorithm>
#include <cstring>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

namespace GameSetting {
	constexpr char title[] = "清華保衛戰 Lights Out";
	constexpr char icon_img_path[] = "./assets/image/game_icon.png";
	constexpr char music_path[] = "./assets/sound/BackgroundMusic.ogg";
	// The window starts as big as fits in this share of the screen.
	constexpr double max_screen_share = 0.9;
}

Game::Game(bool test_mode) :
	scene_type{SceneType::MENU}, frame{nullptr}, scale{1}, offset_x{0}, offset_y{0},
	display{nullptr}, timer{nullptr}, event_queue{nullptr}
{
	DataCenter *DC = DataCenter::get_instance();
	GAME_ASSERT(al_init(), "failed to initialize allegro.");
	if(test_mode) return;

	bool addon_init = true;
	addon_init &= al_init_primitives_addon();
	addon_init &= al_init_font_addon();
	addon_init &= al_init_ttf_addon();
	addon_init &= al_init_image_addon();
	addon_init &= al_init_acodec_addon();
	GAME_ASSERT(addon_init, "failed to initialize allegro addons.");

	bool event_init = true;
	event_init &= al_install_keyboard();
	event_init &= al_install_mouse();
	event_init &= al_install_audio();
	GAME_ASSERT(event_init, "failed to initialize allegro events.");

	GAME_ASSERT(timer = al_create_timer(1.0 / DC->FPS), "failed to create timer.");
	GAME_ASSERT(event_queue = al_create_event_queue(), "failed to create event queue.");
	al_set_new_window_title(GameSetting::title);
	// Loaded before the window opens, so a saved fullscreen setting opens fullscreen right away.
	DC->load_save();
	create_display();
	game_init();
}

void
Game::game_init() {
	DataCenter *DC = DataCenter::get_instance();
	al_register_event_source(event_queue, al_get_keyboard_event_source());
	al_register_event_source(event_queue, al_get_mouse_event_source());
	al_register_event_source(event_queue, al_get_timer_event_source(timer));

	GAME_ASSERT(SoundCenter::get_instance()->init(), "failed to initialize sound.");
	FontCenter::get_instance()->init();
	int default_flags = al_get_new_bitmap_flags();
	al_set_new_bitmap_flags(default_flags | ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
	GAME_ASSERT(frame = al_create_bitmap(DC->window_width, DC->window_height), "failed to create frame.");
	// Everything else must load without smoothing to keep pixel art sharp.
	al_set_new_bitmap_flags(default_flags);
	PixelCanvas::get_instance()->init();
	LightCenter::get_instance()->init();
	SoundCenter::get_instance()->play_music(GameSetting::music_path);

	scene = Scene::create(scene_type);
	al_start_timer(timer);
	debug_log("Game initialized.\n");
}

// Allegro 5.2.7 crashes on macOS when ALLEGRO_FULLSCREEN_WINDOW is switched off, so fullscreen is
// toggled by closing the window and opening a new one. Allegro keeps every loaded image meanwhile
// by moving it to memory, and al_convert_memory_bitmaps() moves it back.
void
Game::create_display() {
	DataCenter *DC = DataCenter::get_instance();
	if(display) {
		al_unregister_event_source(event_queue, al_get_display_event_source(display));
		al_destroy_display(display);
		display = nullptr;
	}
	int w = DC->window_width, h = DC->window_height;
	if(DC->fullscreen) al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);
	else {
		// Allegro measures windows in physical pixels, so on high-DPI screens like Retina a 1280x720
		// window is tiny. Enlarge it by the largest whole number that fits.
		ALLEGRO_MONITOR_INFO monitor;
		if(al_get_monitor_info(0, &monitor)) {
			double fit = std::min((monitor.x2 - monitor.x1) * GameSetting::max_screen_share / w,
				(monitor.y2 - monitor.y1) * GameSetting::max_screen_share / h);
			int window_scale = std::max(1, static_cast<int>(fit));
			w *= window_scale;
			h *= window_scale;
		}
		al_set_new_display_flags(ALLEGRO_RESIZABLE);
	}
	if(!(display = al_create_display(w, h)) && DC->fullscreen) {
		DC->fullscreen = false;
		return create_display();
	}
	GAME_ASSERT(display, "failed to create display.");
	al_convert_memory_bitmaps();
	al_set_display_icon(display, ImageCenter::get_instance()->get(GameSetting::icon_img_path));
	al_register_event_source(event_queue, al_get_display_event_source(display));
	debug_log("<Game> display %d x %d\n", al_get_display_width(display), al_get_display_height(display));
}

Game::~Game() {
	LightCenter::get_instance()->destroy();
	PixelCanvas::get_instance()->destroy();
	if(frame) al_destroy_bitmap(frame);
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
}

void
Game::execute() {
	DataCenter *DC = DataCenter::get_instance();
	bool run = true;
	while(run) {
		ALLEGRO_EVENT event;
		al_wait_for_event(event_queue, &event);
		switch(event.type) {
			case ALLEGRO_EVENT_TIMER: {
				run &= game_update();
				// Skip drawing while behind schedule so that the game speed stays constant.
				if(run && al_is_event_queue_empty(event_queue)) game_draw();
				break;
			} case ALLEGRO_EVENT_DISPLAY_CLOSE: {
				run = false;
				break;
			} case ALLEGRO_EVENT_DISPLAY_RESIZE: {
				// The player dragged the window's edge; update_display() fits the frame to the new size.
				if(event.display.source == display) al_acknowledge_resize(display);
				break;
			} case ALLEGRO_EVENT_KEY_DOWN: {
				DC->key_state[event.keyboard.keycode] = true;
				break;
			} case ALLEGRO_EVENT_KEY_UP: {
				DC->key_state[event.keyboard.keycode] = false;
				break;
			} case ALLEGRO_EVENT_MOUSE_AXES: {
				DC->mouse.x = (event.mouse.x - offset_x) / scale;
				DC->mouse.y = (event.mouse.y - offset_y) / scale;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
				if(event.mouse.button < DataCenter::MOUSE_BUTTON_MAX) DC->mouse_state[event.mouse.button] = true;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
				if(event.mouse.button < DataCenter::MOUSE_BUTTON_MAX) DC->mouse_state[event.mouse.button] = false;
				break;
			} default: break;
		}
	}
}

void
Game::test_levels() {
	size_t rooms = 0;
	for(int zone = 1; zone <= Level::ZONE_COUNT; ++zone) {
		Level level;
		level.load(zone);
		rooms += level.rooms.size();
	}
	printf("All %d zones loaded, %zu rooms in total.\n", Level::ZONE_COUNT, rooms);
}

bool
Game::game_update() {
	DataCenter *DC = DataCenter::get_instance();
	SceneType next = scene->update();
	if(next != scene_type) {
		scene_type = next;
		scene = Scene::create(next);
		if(!scene) return false;
	}
	SoundCenter::get_instance()->update();
	update_display();
	// The states of the current frame become the previous states of the next frame.
	memcpy(DC->prev_key_state, DC->key_state, sizeof(DC->key_state));
	memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));
	return true;
}

void
Game::update_display() {
	DataCenter *DC = DataCenter::get_instance();
	bool is_fullscreen = al_get_display_flags(display) & ALLEGRO_FULLSCREEN_WINDOW;
	if(is_fullscreen != DC->fullscreen) create_display();
	double w = al_get_display_width(display), h = al_get_display_height(display);
	scale = std::min(w / DC->window_width, h / DC->window_height);
	offset_x = (w - DC->window_width * scale) / 2;
	offset_y = (h - DC->window_height * scale) / 2;
}

void
Game::game_draw() {
	DataCenter *DC = DataCenter::get_instance();
	al_set_target_bitmap(frame);
	scene->draw();
	al_set_target_backbuffer(display);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	al_draw_scaled_bitmap(frame, 0, 0, DC->window_width, DC->window_height,
		offset_x, offset_y, DC->window_width * scale, DC->window_height * scale, 0);
	al_flip_display();
}
