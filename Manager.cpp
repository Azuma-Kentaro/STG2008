#include <DxLib.h>
#include <fstream>
#include <iostream>
#include <ios>
#include <boost/tuple/tuple_io.hpp>
#include "Game.h"
#include "State.h"
#include "Manager.h"

extern CGame* Game;

namespace {

	const std::string HEADER("STG_Replay_File");
/*
	enum Key{
		Up = 1,
		Down = 2,
		Left = 4,
		Right = 8,
		Bom = 16,
		Shot = 32,
		Slow = 64,
		Pause = 128,
		Enter = 256
	};
*/
}

bool KeyState::IsUp(){return (_state & Key::Up) != 0;}
bool KeyState::IsDown(){return (_state & Key::Down) != 0;}
bool KeyState::IsLeft(){return (_state & Key::Left) != 0;}
bool KeyState::IsRight(){return (_state & Key::Right) != 0;}
bool KeyState::IsBom(){return (_state & Key::Bom) != 0;}
bool KeyState::IsShot(){return (_state & Key::Shot) != 0;}
bool KeyState::IsSlow(){return (_state & Key::Slow) != 0;}
bool KeyState::IsEsc(){return (_state & Key::Pause) != 0;}
bool KeyState::IsEnter(){return (_state & Key::Enter) != 0;}

void CKeyManager::Init()
{
	// ログの初期化
	_log.clear();

	// ゲーム時間の初期化
	played_time = 0;
}

void CKeyManager::Update()
{
	static int prev_state;

	played_time++;
	if(Game->State.ReplayMode){
		if(_iterator != _log.end()){
			frame temp = *_iterator;

			if(temp.get<0>() == played_time){
				_input = temp.get<1>();
				_iterator++;
			}
		}
	}
	else{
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

		if(_input != temp){
			_input = temp;
			if(!Game->Pause) _log.push_back(frame(played_time, temp));
		}
	}
}

void CKeyManager::Save(std::string path)
{
	std::ofstream file(path.c_str(), std::ios_base::out);

	file << HEADER << std::endl;
	file << Game->State.PlayerType << std::endl;
	file << seed << std::endl << std::flush;
	
	std::list<frame, boost::pool_allocator<frame> >::iterator i = _log.begin();
	std::list<frame, boost::pool_allocator<frame> >::iterator end = _log.end();
	for(;i!=end; i++)
		file << *i;
}

void CKeyManager::Load(std::string path)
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

		_iterator = _log.begin();
	}
	else{
		throw std::ios_base::failure("inlegale file error");
	}
}