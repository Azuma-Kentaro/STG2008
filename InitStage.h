#ifndef ___InitStage
#define ___InitStage

#include "Stage.h"
#include "New_Scene.h"
#include "InitializeScene.h"

namespace Game{

namespace Stage{

class InitStage : Stage{
public:	
	int title; // 背景グラフィック
	
	void Init();

	InitStage();
	~InitStage();
	
	void Update();
	void Draw();
};

} // namespace Stage

namespace Scene{
class InitInitScene : public InitializeScene{
public:
	InitInitScene(const Initializer &init, const Constructor &fact);
	
	void Draw();
};

class InitScene : public Game::Scene::Scene{
public:
	void Update();
	void Draw();
};

}// namespace Stage
}// namespace Game

#endif