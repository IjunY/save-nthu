#ifndef LEVELSELECTSCENE_H_INCLUDED
#define LEVELSELECTSCENE_H_INCLUDED

#include <vector>
#include "Button.h"
#include "Scene.h"

class LevelSelectScene : public Scene
{
public:
	LevelSelectScene();
	SceneType update() override;
	void draw() override;
private:
	Button back;
	std::vector<Button> zones;
};

#endif
