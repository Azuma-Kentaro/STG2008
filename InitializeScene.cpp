#include "InitializeScene.h"

namespace Game{
namespace Scene{

	InitializeScene::InitializeScene(const boost::function0<void> &init, const boost::function0<Scene*> &fact)
	: thread(boost::bind(&InitializeScene::Init,this)),
		factory(fact), initializer(init), isThreadRuning(true){}

	void InitializeScene::Init(){
		// Stageクラスの初期化メソッドを呼び出す
		initializer();

		// フラグを変更する
		boost::mutex::scoped_lock lock(mutex);
		isThreadRuning = true;
		condition.notify_one();
	}

	void InitializeScene::Update(){
		boost::mutex::scoped_lock lock(mutex);

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);
		xt.nsec += 10000; // 10msec

		if(condition.timed_wait(lock, xt)) {
			// 新しいsceneクラスに交代する
			SceneManager::getManager().Change(factory());
		}
	}

} // namespace Scene
} // namespace Game