#ifndef MENUSCENE_H_INCLUDED
#define MENUSCENE_H_INCLUDED

#include "Button.h"
#include "Scene.h"

class MenuScene : public Scene
{
public:
	MenuScene();
	SceneType update() override;
	void draw() override;
private:
	Button start, level_select, tutorial, settings, quit;
	double time = 0;
};

#endif
