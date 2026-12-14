#ifndef BATTLESCENE_H_INCLUDED
#define BATTLESCENE_H_INCLUDED

#include <vector>
#include "Button.h"
#include "Intro.h"
#include "Scene.h"
#include "Tutorial.h"
#include "../UI.h"

class Lamp;

class BattleScene : public Scene
{
public:
	BattleScene();
	SceneType update() override;
	void draw() override;
private:
	enum class STATE {
		INTRO,     // -> PLAYING
		PLAYING,   // -> PAUSED, RESTORING, KO
		PAUSED,    // -> PLAYING
		RESTORING, // lamps turn warm white one by one, then the zone is won
		KO         // the screen fades to black, then the zone is lost
	};
	void start_restoring();
	SceneType finish(bool won);
	STATE state = STATE::INTRO;
	double state_time = 0;
	std::vector<Lamp*> restore_order;
	size_t restored = 0;
	UI ui;
	Intro intro;
	Tutorial tutorial;
	Button resume, menu;
};

#endif
