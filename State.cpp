#include"State.h"
#include"DxLib.h"
extern int White;

CState::CState()
: Score(0), PlayerNum(0), Power(0), ReplayMode(false)
{}

void CState::InitState(int i){
	Score = 0;
	PlayerNum = 2;
	Power = 500;
	PlayerType = i;
}

void CState::Draw() const
{
	DrawFormatString(460, 80, White, "Score  %d", Score);
	DrawFormatString(460, 100, White, "Player  %d", PlayerNum);
	DrawFormatString(460, 120, White, "Power  %d.%02d", Power / 100, Power % 100);
}

void CState::AddScore(int score){ Score += score; }
void CState::AddPlayerNum(){ PlayerNum++; }
void CState::DecPlayerNum(){ PlayerNum--; }

void CState::AddPower(int power){
	Power += power; 
	if(Power > 500)
		Power = 500;
}

void CState::DecPower(int power){ 
	Power -= power; 
	if(Power < 0)
		Power = 0;
}

void CState::SetPower(int power){ Power = power; }
int CState::GetPower() const{ return Power; }
int CState::GetPlayerNum() const{ return PlayerNum; } 