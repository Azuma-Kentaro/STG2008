#include"Option.h"
#include"DxLib.h"
#include"Game.h"
#include"Shot.h"
#include"State.h"
#include"MyShip.h"

extern CGame* Game;
extern int Option;

//================================================//
COption::COption(double dx, double dy)
: CMover(&Game->OptionList, Game->GetMyShip()->X + dx, Game->GetMyShip()->Y + dy),
 _dx(dx), _dy(dy)
{
	OldPower = Game->State.GetPower();
	GraphicHandle = Game->Resource.GetPlayerGraphicHandle(1);
}

void COption::Update(){
	if(CMyShip* MyShip = Game->GetMyShip()){
		X = MyShip->X + _dx;
		Y = MyShip->Y + _dy;
	}
	else{
		TaskManager->remove(this);
	}
}

void COption::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
}
//==================================================//
COptionA::COptionA(double dx, double dy)
: COption(dx, dy) 
{}

void COptionA::Shot(){
	Game->ShotList.add(new CSubShot(X, Y, 270.0));
}

void COptionA::MakeOption(){
	Game->OptionList.clear();
	if(CMyShip* MyShip = Game->GetMyShip()){
		switch(Game->State.GetPower()/ 100){
			case 1:
				Game->OptionList.add(new COptionA(0.0, 25.0));
				break;
			case 2:
				Game->OptionList.add(new COptionA(-15.0, 25.0));
				Game->OptionList.add(new COptionA( 15.0, 25.0));
				break;
			case 3:
				Game->OptionList.add(new COptionA(  0.0, 25.0));
				Game->OptionList.add(new COptionA(-30.0, 15.0));
				Game->OptionList.add(new COptionA( 30.0, 15.0));
				break;
			case 4:
				Game->OptionList.add(new COptionA(-15.0, 25.0));
				Game->OptionList.add(new COptionA( 15.0, 25.0));
				Game->OptionList.add(new COptionA(-30.0, 15.0));
				Game->OptionList.add(new COptionA( 30.0, 15.0));
				break;
			case 5:
				Game->OptionList.add(new COptionA(  0.0, 25.0));
				Game->OptionList.add(new COptionA(-15.0, 25.0));
				Game->OptionList.add(new COptionA( 15.0, 25.0));
				Game->OptionList.add(new COptionA(-30.0, 15.0));
				Game->OptionList.add(new COptionA( 30.0, 15.0));
				break;
			default:
				break;
		}
	}
}

//==================================================//
COptionB::COptionB(double x, double y)
: COption(x, y)
{}

void COptionB::Shot(){
	Game->BeamList.add(new CBeam(this));
}

void COptionB::MakeOption(){
	Game->OptionList.clear();
	if(CMyShip* MyShip = Game->GetMyShip()){
		switch(Game->State.GetPower()/ 100){
			case 1:
				Game->OptionList.add(new COptionB(  0.0, 25.0));
				break;
			case 2:
				Game->OptionList.add(new COptionB(-30.0, 25.0));
				Game->OptionList.add(new COptionB( 30.0, 25.0));
				break;
			case 3:
				Game->OptionList.add(new COptionB(  0.0, 25.0));
				Game->OptionList.add(new COptionB(-50.0, 25.0));
				Game->OptionList.add(new COptionB( 50.0, 25.0));
				break;
			case 4:
				Game->OptionList.add(new COptionB(-30.0, 25.0));
				Game->OptionList.add(new COptionB( 30.0, 25.0));
				Game->OptionList.add(new COptionB(-50.0, 25.0));
				Game->OptionList.add(new COptionB( 50.0, 25.0));
				break;
			case 5:
				Game->OptionList.add(new COptionB(  0.0, 25.0));
				Game->OptionList.add(new COptionB(-30.0, 25.0));
				Game->OptionList.add(new COptionB( 30.0, 25.0));
				Game->OptionList.add(new COptionB(-50.0, 25.0));
				Game->OptionList.add(new COptionB( 50.0, 25.0));
				break;
			default:
				break;
		}
	}
}

//=========================================================//

COptionC::COptionC(double x, double y)
: COption(x, y)
{}

void COptionC::Shot(){
	Game->ShotList.add(new CHomingShot(X, Y));
}

void COptionC::MakeOption(){
	Game->OptionList.clear();
	if(CMyShip* MyShip = Game->GetMyShip()){
		switch(Game->State.GetPower()/ 100){
			case 1:
				Game->OptionList.add(new COptionC(  0.0, 25.0));
				break;
			case 2:
				Game->OptionList.add(new COptionC(-30.0, 25.0));
				Game->OptionList.add(new COptionC( 30.0, 25.0));
				break;
			case 3:
				Game->OptionList.add(new COptionC(  0.0, 25.0));
				Game->OptionList.add(new COptionC(-50.0, 25.0));
				Game->OptionList.add(new COptionC( 50.0, 25.0));
				break;
			case 4:
				Game->OptionList.add(new COptionC(-30.0, 25.0));
				Game->OptionList.add(new COptionC( 30.0, 25.0));
				Game->OptionList.add(new COptionC(-50.0, 25.0));
				Game->OptionList.add(new COptionC( 50.0, 25.0));
				break;
			case 5:
				Game->OptionList.add(new COptionC(  0.0, 25.0));
				Game->OptionList.add(new COptionC(-30.0, 25.0));
				Game->OptionList.add(new COptionC( 30.0, 25.0));
				Game->OptionList.add(new COptionC(-50.0, 25.0));
				Game->OptionList.add(new COptionC( 50.0, 25.0));
				break;
			default:
				break;
		}
	}
}
