#ifndef ___Class_Stage
#define ___Class_Stage

#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>
#include "Object.h"
#include "InputManager.h"
#include "State.h"

namespace Game{
namespace Stage{

// 実際にはObjectと違いは存在しないがクラス設計上作成した。
class Stage : Game::Object{};

class GameStage: Stage{
protected:
	boost::shared_ptr<InputManager> input;
	boost::shared_ptr<CState> state;
	
public:
	GameStage();
	virtual ~GameStage(){}
};

}
}
#endif