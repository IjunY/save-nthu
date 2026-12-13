#ifndef SCENE_H_INCLUDED
#define SCENE_H_INCLUDED

#include <memory>

enum class SceneType {
	MENU,         // -> BATTLE, LEVEL_SELECT, SETTINGS, EXIT
	LEVEL_SELECT, // -> BATTLE, MENU
	SETTINGS,     // -> MENU
	BATTLE,       // -> RESULT, ENDING, MENU
	RESULT,       // -> BATTLE, MENU
	ENDING,       // -> MENU
	EXIT
};

class Scene
{
public:
	static std::unique_ptr<Scene> create(SceneType type);
	virtual ~Scene() {}
	// Returns the scene of the next frame. Returning another type switches to a new scene.
	virtual SceneType update() = 0;
	virtual void draw() = 0;
};

#endif
