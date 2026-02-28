#include <DxLib.h>
#include <fstream>
#include <ios>
#include <boost/tuple/tuple_io.hpp>
#include "InputManager.h"
#include "State.h"
#include "Game.h"

extern CGame *Game;

const std::string HEADER("STG_Replay_File");

void RawInputManager::Update(){
	char buf[256];
	GetHitKeyStateAll(buf);
	
	int temp = 0;
	if(buf[KEY_INPUT_UP]) temp |= Key::Up; // up
	if(buf[KEY_INPUT_DOWN]) temp |= Key::Down; // down
	if(buf[KEY_INPUT_LEFT]) temp |= Key::Left; // left
	if(buf[KEY_INPUT_RIGHT]) temp |= Key::Right; // right
	if(buf[KEY_INPUT_Z]) temp |= Key::Shot; // shoot
	if(buf[KEY_INPUT_X]) temp |= Key::Bom; // bom
	if(buf[KEY_INPUT_LSHIFT]) temp |= Key::Slow; // slow
	if(buf[KEY_INPUT_ESCAPE]) temp |= Key::Pause; // puase
	if(buf[KEY_INPUT_RETURN]) temp |= Key::Enter; // enter
	_input = temp;
}

void InputManager::Update(unsigned int nowtime){	
	if(Game->State.ReplayMode){
		if(_it != _log.end()){
			frame temp = *_it;

			if(temp.get<0>() == nowtime){
				_input = temp.get<1>();
				_it++;
			}
		}
	}
	else{
		unsigned int temp = RawInputManager::getInput();
		if(temp != _input){
			_log.push_back(frame(nowtime, temp));
			_input = temp;
		}
	}
}

void InputManager::Save(std::string path)
{
	std::ofstream file(path.c_str(), std::ios_base::out);

	file << HEADER << std::endl;
	file << Game->State.PlayerType << std::endl;
	file << seed << std::endl << std::flush;
	
	list::iterator i = _log.begin();
	list::iterator end = _log.end();
	for(;i!=end; i++)
		file << *i;
}

void InputManager::Load(std::string path)
{
	std::ifstream file(path.c_str(),std::ios_base::in);

	int pType;	//機体の種類（外部読み取り）
	std::string buf;
	file >> buf >> pType >> seed;
	Game->State.InitState(pType);

	_log.clear();
	if(buf == HEADER){
		while(!file.eof()){
			frame temp;
			file >> temp;
			_log.push_back(temp);
		}

		_it = _log.begin();
	}
	else{
		throw std::ios_base::failure("inlegale file error");
	}
}