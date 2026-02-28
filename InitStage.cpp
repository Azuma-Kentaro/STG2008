#include <DxLib.h>

#include "InitStage.h"
#include "New_Scene.h"
#include "InitializeScene.h"

namespace Game{
namespace Stage{

InitStage::InitStage(): title(0){
	Game::Scene::SceneManager::getManager().Change(
		new Game::Scene::InitInitScene(bind(&InitStage::Init, this), new_ptr<Game::Scene::InitScene>())
	);
}

void InitStage::Init(){	
	// ローディング処理
	title = LoadGraph("title.png");
}

InitStage::~InitStage(){
	if(title != -1) DeleteGraph(title);
}

void InitStage::Update(){
}

void InitStage::Draw(){
}

} // namespace Game

namespace Scene{

InitInitScene::InitInitScene(const Initializer &init, const Constructor &fact)
	: InitializeScene(init, fact){}
	
void InitInitScene::Draw(){}
	
void InitScene::Draw(){}

void InitScene::Update(){}

} // namespace Scene
} // namespace Stage