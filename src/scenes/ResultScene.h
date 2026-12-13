#ifndef RESULTSCENE_H_INCLUDED
#define RESULTSCENE_H_INCLUDED

#include "Button.h"
#include "Scene.h"

class ResultScene : public Scene
{
public:
	ResultScene();
	SceneType update() override;
	void draw() override;
private:
	bool won;
	Button next, menu;
};

#endif
