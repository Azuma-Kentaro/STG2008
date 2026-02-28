#ifndef ___Class_InitializeScene
#define ___Class_InitializeScene

#include <boost/thread.hpp>
#include <boost/function.hpp>
#include <boost/lambda/construct.hpp>
#include <boost/bind.hpp>
#include "New_Scene.h"

using boost::lambda::new_ptr;
using boost::bind;
typedef boost::function0<void> Initializer;
typedef boost::function0<Game::Scene::Scene *> Constructor;

namespace Game{
	namespace Scene{
	
		// 汎用初期化Sceneクラス
		// 派生クラスは画面表示関係のみ操作すればよい
		class InitializeScene : public Scene{
		private:
			// 初期化スレッドFlag
			volatile bool isThreadRuning;
			
			// Stageクラスの初期化メソッド void()型
			//   boost::bind(T::init, this)で可能
			boost::function0<void> initializer;
			
			// 次のSceneクラスのファクトリ Scene*()型
			//   boost::new_ptr<T>()を使用することで可能
			boost::function0<Scene*> factory;
			
			// スレッド管理クラス
			boost::thread thread;
			boost::mutex mutex;
			boost::condition_variable condition;
			
			void Init();

		public:
		
			// コンストラクタ
			// Stageクラスの初期化メソッドを代入する。
			//     boost::bind(hogehogeStage::Init, this)
			// などを使用することで代入可能
			InitializeScene(const boost::function0<void> &init, const boost::function0<Scene*> &fact);
			
			void Update();
		};
	}
}
#endif