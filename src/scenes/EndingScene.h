#ifndef ENDINGSCENE_H_INCLUDED
#define ENDINGSCENE_H_INCLUDED

#include "Scene.h"

class EndingScene : public Scene
{
public:
	SceneType update() override;
	void draw() override;
private:
	double time = 0;
};

#endif
