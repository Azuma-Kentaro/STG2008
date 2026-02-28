#include<cmath>
#include"MyShip.h"
#include"Mover.h"
#include"DxLib.h"
#include"Game.h"
#include"Shot.h"
#include"Bullet.h"
#include"Enemy.h"
#include"State.h"
#include"Bomb.h"
#include"Item.h"
#include"Option.h"
#include "Manager.h"
#include <algorithm>

static const double sqrt2 = 1 / sqrt(2.0);
static const double MinX = 10, MinY = 10, MaxX = 400, MaxY = 460; 
extern int White;
extern int ship;
extern CGame* Game;
#define PI 3.14
int COption::OldPower;

//==================CMyShipクラス=====================//

CMyShip::CMyShip(double x, double y)
:	CMover(NULL, x, y, -3.0, 3.0, -3.0, 3.0), ShotTime(0), Vit(1.0)
{
	VX = 4.0;
	VY = 4.0;
	GraphicHandle = Game->Resource.GetPlayerGraphicHandle(0);
}

void CMyShip::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CMyShip::Update(){
	const int MaxShotTime = 11;

	KeyState keystate = Game->KeyManager.getInput();
	if(ShotTime == 0 && keystate.IsShot()){
		Shot();
		ShotTime = MaxShotTime;
		CTaskManager::iterator i = Game->OptionList.begin();
		CTaskManager::iterator end = Game->OptionList.end();
		for(; i!=end; ++i){
			dynamic_cast<COption*>(*i)->Shot();
		}
	}
	if(ShotTime > 0) ShotTime--;

	double vx = 4.0, vy = 4.0;
	//移動処理
	if(keystate.IsSlow()){
		vx = 2.0;
		vy = 2.0;
	}
	else{
		vx = VX;
		vy = VY;
	}

	if(keystate.IsLeft()) vx = -vx;
	else if(!keystate.IsRight()) vx = 0.0;

	if(keystate.IsUp() == 1) vy = -vy;
	else if(!keystate.IsDown()) vy = 0.0;

	if(vx != 0.0 && vy != 0.0){
		vx *= sqrt2;
		vy *= sqrt2;
	}
	X += vx;
	Y += vy;

	if(X > MaxX)
		X = MaxX;
	else if(X < MinX)
		X = MinX; 

	if(Y < MinY)
		Y = MinY;
	else if(Y > MaxY)
		Y = MaxY;
}

void CMyShip::Draw()
{
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
	DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
//	DrawFormatString(10, 450, White, "%lf  %lf", X, Y);
}

//通常時の自機を表すクラス
CNormalMyShip::CNormalMyShip(double x, double y)
:	CMyShip(x, y)
{}

//ピチューン時の自機を表すクラス
CMyShipCrash::CMyShipCrash(double x, double y)
: CMyShip(x, y)
{
	SetDrawBright(255, 64, 64);
}

CMyShipCrash::~CMyShipCrash(){
	SetDrawBright(255, 255, 255);
}

//復活時の自機を表すクラス(点滅で当たり判定なし)
CRevivalMyShip::CRevivalMyShip(double x, double y)
: CMyShip(x, y)
{
	Vit = 500.0;
}

void CRevivalMyShip::Draw(){
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(255 * cos(Time * 2.0 / PI)));
	CMyShip::Draw();
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//出現時の自機(画面下から登場。操作不可）
CAppearingMyShip::CAppearingMyShip()
: CMyShip(205, 480)
{}

//====================================================================//
//==========================自機タイプ１==============================//
//====================================================================//
//通常の自機
CNormalMyShipType1::CNormalMyShipType1(double x, double y)
: CNormalMyShip(x, y)
{}

void CNormalMyShipType1::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CNormalMyShipType1::Update(){
	//自機に共通の処理
	CMyShip::Update();

	KeyState keystate = Game->KeyManager.getInput();

	//追加された処理//
	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionA::MakeOption();

	if(keystate.IsBom() == 1 && !Game->BombActive && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType1(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	//ピチューン
	if(Vit <= 0){
		CMyShip *p = new CMyShipType1Crash(X, Y);
		Game->SetMyShip(p);
		delete this;
	}
}

//無敵状態の自機
CRevivalMyShipType1::CRevivalMyShipType1(double x, double y)
: CRevivalMyShip(x, y)
{}

void CRevivalMyShipType1::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CRevivalMyShipType1::Update(){
	CMyShip::Update();

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionA::MakeOption();

	if(Game->KeyManager.getInput().IsBom() && !Game->BombActive && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType1(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	if(Time > 360){
		CMyShip* p = new CNormalMyShipType1(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
	Time++;
}

//被弾したときの自機
CMyShipType1Crash::CMyShipType1Crash(double x, double y)
: CMyShipCrash(x, y)
{}

void CMyShipType1Crash::Update(){
	//ボムボタンを押せば蘇生可能
	if(Game->KeyManager.getInput().IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(200);
		CMyShip *p = new CRevivalMyShipType1(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;	
	}
	if(Time > 120){
		//新しい自機を復活
		Game->State.DecPlayerNum();
		Game->State.DecPower(300);
		CMyShip* p = new CAppearingMyShipType1();
		Game->SetMyShip(p);
		for(int i = -1; i < 2; i++)
			Game->ItemList.add(new CBPowerItem(X + i * 20, Y));
		delete this;
		return;
	}

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionA::MakeOption();

	Time++;
}

//画面下から沸いてくる自機（操作不可）
CAppearingMyShipType1::CAppearingMyShipType1()
: CAppearingMyShip()
{
	COption::OldPower = 0;
}

void CAppearingMyShipType1::Update(){
	Y -= 1.0;

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionA::MakeOption();

	if(Y <= 445){
		CMyShip* p = new CRevivalMyShipType1(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
}

//====================================================================//
//==========================自機タイプ２==============================//
//====================================================================//
//通常の自機
CNormalMyShipType2::CNormalMyShipType2(double x, double y)
: CNormalMyShip(x, y)
{}

void CNormalMyShipType2::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CNormalMyShipType2::Update(){
	//自機に共通の処理
	CMyShip::Update();

	//追加された処理//
	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionB::MakeOption();

	KeyState keystate = Game->KeyManager.getInput();
	//ショットボタンが押されてない場合、レーザーを消す
	if(!keystate.IsShot())
		Game->BeamList.clear();

	//ボム
	if(keystate.IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType2(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	//ピチューン
	if(Vit <= 0){
		CMyShip *p = new CMyShipType2Crash(X, Y);
		Game->SetMyShip(p);
		delete this;
	}
}

//無敵状態の自機
CRevivalMyShipType2::CRevivalMyShipType2(double x, double y)
: CRevivalMyShip(x, y)
{}

void CRevivalMyShipType2::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CRevivalMyShipType2::Update(){
	CMyShip::Update();

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionB::MakeOption();

	KeyState keystate = Game->KeyManager.getInput();
	//ボム
	if(keystate.IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType2(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	//ショットボタンが押されてない場合、レーザーを消す
	if(!keystate.IsShot())
		Game->BeamList.clear();

	if(Time > 360){
		CMyShip* p = new CNormalMyShipType2(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
	Time++;
}

//被弾したときの自機
CMyShipType2Crash::CMyShipType2Crash(double x, double y)
: CMyShipCrash(x, y)
{}

void CMyShipType2Crash::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	//ボムボタンを押せば蘇生可能
	if(keystate.IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(200);
		CMyShip *p = new CRevivalMyShipType2(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;	
	}
	if(Time > 120){
		//新しい自機を復活
		Game->State.DecPlayerNum();
		Game->State.DecPower(300);
		CMyShip* p = new CAppearingMyShipType2();
		Game->SetMyShip(p);
		for(int i = -1; i < 2; i++)
			Game->ItemList.add(new CBPowerItem(X + i * 20, Y));
		delete this;
		return;
	}

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionB::MakeOption();

	Time++;
}

//画面下から沸いてくる自機（操作不可）
CAppearingMyShipType2::CAppearingMyShipType2()
: CAppearingMyShip()
{
	COption::OldPower = 0;
}

void CAppearingMyShipType2::Update(){
	Y -= 1.0;

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionB::MakeOption();

	if(Y <= 445){
		CMyShip* p = new CRevivalMyShipType2(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
}

//====================================================================//
//==========================自機タイプ３==============================//
//====================================================================//
//通常の自機
CNormalMyShipType3::CNormalMyShipType3(double x, double y)
: CNormalMyShip(x, y)
{}

void CNormalMyShipType3::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CNormalMyShipType3::Update(){
	//自機に共通の処理
	CMyShip::Update();
	//追加された処理//
	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionC::MakeOption();

	if(Game->KeyManager.getInput().IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType3(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	//ピチューン
	if(Vit <= 0){
		CMyShip *p = new CMyShipType3Crash(X, Y);
		Game->SetMyShip(p);
		delete this;
	}
}

//無敵状態の自機
CRevivalMyShipType3::CRevivalMyShipType3(double x, double y)
: CRevivalMyShip(x, y)
{}

void CRevivalMyShipType3::Shot(){
	Game->ShotList.add(new CMainShot(X - 20, Y));
	Game->ShotList.add(new CMainShot(X + 20, Y));
}

void CRevivalMyShipType3::Update(){
	CMyShip::Update();

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionC::MakeOption();
	
	if(Game->KeyManager.getInput().IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(100);
		CMyShip* p = new CRevivalMyShipType3(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}

	if(Time > 360){
		CMyShip* p = new CNormalMyShipType3(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
	Time++;
}

//被弾したときの自機
CMyShipType3Crash::CMyShipType3Crash(double x, double y)
: CMyShipCrash(x, y)
{}

void CMyShipType3Crash::Update(){
	//ボムボタンを押せば蘇生可能
	if(Game->KeyManager.getInput().IsBom() && !(Game->BombActive) && Game->State.GetPower() >= 100){
		Game->BombList.add(new CNormalBomb());
		Game->State.DecPower(200);
		CMyShip *p = new CRevivalMyShipType3(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;	
	}
	if(Time > 120){
		//新しい自機を復活
		Game->State.DecPlayerNum();
		Game->State.DecPower(300);
		CMyShip* p = new CAppearingMyShipType3();
		Game->SetMyShip(p);
		for(int i = -1; i < 2; i++)
			Game->ItemList.add(new CBPowerItem(X + i * 20, Y));
		delete this;
		return;
	}

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionC::MakeOption();

	Time++;
}

//画面下から沸いてくる自機（操作不可）
CAppearingMyShipType3::CAppearingMyShipType3()
: CAppearingMyShip()
{
	COption::OldPower = 0;
}

void CAppearingMyShipType3::Update(){
	Y -= 1.0;

	if(Game->State.GetPower() / 100 - COption::OldPower / 100 != 0)
		COptionC::MakeOption();

	if(Y <= 445){
		CMyShip* p = new CRevivalMyShipType3(X, Y);
		Game->SetMyShip(p);
		delete this;
		return;
	}
}