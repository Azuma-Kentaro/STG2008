#include"Item.h"
#include<cmath>
#include"State.h"
#include"Game.h"
#include"MyShip.h"
#include"DxLib.h"

extern CGame* Game;
extern int Item[10];

//=======================================================//
CItem::CItem(double x, double y)
:CMover(&Game->ItemList, x, y, -8.0, 8.0, -8.0, 8.0), AutoMode(false)
{
	VX = 0.0;
	VY = -0.6;
	AX = 0.0;
	AY = 0.005;
}

void CItem::Update(){
	CMyShip* MyShip = Game->GetMyShip();

//自機が存在するかどうか
	if(MyShip){
	//座標の更新に関する処理
		//自動回収の場合
		if(AutoMode){
			static const double DIST = 60.0;
			double vx, vy, l;
			vx = (MyShip->X - X);
			vy = (MyShip->Y - Y);
			l = sqrt(vx * vx + vy * vy);

			X += (vx / l * 5.0);
			Y += (vy / l * 5.0);
		}
		//自動ではない場合
		else{

			if(MyShip->Y < 150 || Hit(MyShip, -50, 50, -50, 50))
				SetAutoMode(true);
			Y += VY;
			VY += AY;
		}
	}
//自機が存在しない
	else{
		SetAutoMode(false);
		Y += VY;
		VY += AY;
	}

	//座標の調節
	if(X < 10)
		X = 10.0;
	else if(X > 400)
		X = 400.0;
	if(Y < -30)
		Y = -30;
}


void CItem::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
}
//=======================================================//
CSPowerItem::CSPowerItem(double x, double y)
:CItem(x, y)
{
	GraphicHandle = Game->Resource.GetItemGraphicHandle(0);
}

void CSPowerItem::Update(){
	CMyShip* MyShip = Game->GetMyShip();
	
	CItem::Update();
		
		//アイテム取得時
	if(MyShip){
		if(Hit(MyShip)){
			Game->State.AddPower(10);
			TaskManager->remove(this);
			return;
		}
	}
	if (Out()) TaskManager->remove(this);
}
//====================================================//
CBPowerItem::CBPowerItem(double x, double y)
:CItem(x, y)
{
	GraphicHandle = Game->Resource.GetItemGraphicHandle(1);
}

void CBPowerItem::Update(){
	CMyShip* MyShip = Game->GetMyShip();
	
	CItem::Update();
		
		//アイテム取得時
	if(MyShip){
		if(Hit(MyShip)){
			Game->State.AddPower(100);
			TaskManager->remove(this);
			return;
		}
	}
	if (Out()) TaskManager->remove(this);
}
//======================================================//
CScoreItem::CScoreItem(double x, double y)
:CItem(x, y)
{
	GraphicHandle = Game->Resource.GetItemGraphicHandle(2);
}

CScoreItem::CScoreItem(double x, double y, bool automode)
: CItem(x, y)
{
	GraphicHandle = Game->Resource.GetItemGraphicHandle(2);
	SetAutoMode(automode);
}


void CScoreItem::Update(){
	CMyShip* MyShip = Game->GetMyShip();
	
	CItem::Update();
		
	//アイテム取得時
	if(MyShip){
		if(Hit(MyShip)){
			Game->State.AddScore(100);
			TaskManager->remove(this);
			return;
		}
	}
	if (Out()) TaskManager->remove(this);
}
//=======================================================//