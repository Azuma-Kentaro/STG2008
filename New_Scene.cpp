#include <algorithm>
#include "New_Scene.h"

namespace Game{
namespace Scene{

// シングルトン
SceneManager& SceneManager::getManager(){
		static SceneManager instance;
		return instance;
}

void SceneManager::Update(){
	// 実際に交換する
	if(!next){
		std::swap(now, next);
		if(!next) delete next; // 中身は古いもの
		next = 0; // nullポインタを代入
	}
	
	// Update
	now->Update();
}

} // namespace Game
} // namespace Scene