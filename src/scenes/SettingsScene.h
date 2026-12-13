#ifndef SETTINGSSCENE_H_INCLUDED
#define SETTINGSSCENE_H_INCLUDED

#include "Button.h"
#include "Scene.h"

class SettingsScene : public Scene
{
public:
	SettingsScene();
	SceneType update() override;
	void draw() override;
private:
	Button music_down, music_up, sfx_down, sfx_up, fullscreen, back;
};

#endif
