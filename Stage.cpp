#include "Stage.h"
#include "New_Scene.h"

namespace Game{
namespace Stage{

GameStage::GameStage() : input(new InputManager()), state(new CState()){}

} // namespace Game
} // namespace Stage
