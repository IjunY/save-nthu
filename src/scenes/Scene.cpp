#include "Scene.h"
#include "BattleScene.h"
#include "EndingScene.h"
#include "LevelSelectScene.h"
#include "MenuScene.h"
#include "ResultScene.h"
#include "SettingsScene.h"
#include "../Utils.h"

std::unique_ptr<Scene>
Scene::create(SceneType type) {
	switch(type) {
		case SceneType::MENU: return std::make_unique<MenuScene>();
		case SceneType::LEVEL_SELECT: return std::make_unique<LevelSelectScene>();
		case SceneType::SETTINGS: return std::make_unique<SettingsScene>();
		case SceneType::BATTLE: return std::make_unique<BattleScene>();
		case SceneType::RESULT: return std::make_unique<ResultScene>();
		case SceneType::ENDING: return std::make_unique<EndingScene>();
		case SceneType::EXIT: return nullptr;
	}
	GAME_ASSERT(false, "scene type error.");
}
