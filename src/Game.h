#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <memory>
#include <allegro5/allegro.h>
#include "scenes/Scene.h"

class Game
{
public:
	Game(bool test_mode = false);
	~Game();
	void execute();
	void test_levels();
	bool game_update();
	void game_draw();
private:
	void game_init();
	void create_display();
	void update_display();
	SceneType scene_type;
	std::unique_ptr<Scene> scene;
	// Scenes draw on a bitmap with the logical resolution in DataCenter. It is scaled to the display
	// as a whole, so that pixels stay evenly sized in fullscreen.
	ALLEGRO_BITMAP *frame;
	double scale, offset_x, offset_y;
private:
	ALLEGRO_DISPLAY *display;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
};

#endif
