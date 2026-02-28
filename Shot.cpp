#include"Shot.h"
#include<cmath>
#include"DxLib.h"
#include"Game.h"
#include"Enemy.h"
#include"State.h"
#include"Const.h"

extern int Shot;
extern int White;
extern CGame *Game;
extern int SubShot;

CShot::CShot(double x, double y, double dir)
:	CMover(&Game->ShotList, x, y, -15.0, 15.0, -15.0, 15.0), AT(3.0)
{
	Rad = dir / 180.0 * PI;
	VX = 8.0 * cos(Rad);
	VY = 8.0 * sin(Rad);
}

void CShot::Update(){
	X += VX;
	Y += VY;

	//“G‚Æ‚Ì“–‚½‚è”»’è
	CTaskManager::iterator i = Game->EnemyList.begin();
	CTaskManager::iterator end = Game->EnemyList.end();
	for(; i!=end; ++i){
		CEnemy* enemy = dynamic_cast<CEnemy*>(*i);

		//“G‚É“–‚½‚Á‚½‚Æ‚«
		if(Hit(enemy)){
			enemy->Vit -= AT;
			Game->State.AddScore(10);
			TaskManager->remove(this);
			return;
		}	
	}

	if(Out()) TaskManager->remove(this);
}

bool CShot::Out(){
	return X < -5 || X > 420 ||
		   Y < 0  || Y > 500;
}

void CShot::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, Rad, GraphicHandle, TRUE);
	//DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
}
//=============================================================//
CMainShot::CMainShot(double x, double y)
: CShot(x, y, 270.0)
{
	GraphicHandle = Game->Resource.GetPlayerGraphicHandle(2);
	AT = 5.0;
}

//=============================================================//
CSubShot::CSubShot(double x, double y, double dir)
: CShot(x, y, dir)
{
	GraphicHandle = Game->Resource.GetPlayerGraphicHandle(3);
	AT = 3.0;
}

//=============================================================//
CHomingShot::CHomingShot(double x, double y)
: CShot(x, y, 270.0), Enemy(NULL)
{}

void CHomingShot::Update(){
	if(Enemy == NULL){
		if(!Game->EnemyList.Empty()){
			CTaskManager::iterator i = Game->EnemyList.begin();
			CTaskManager::iterator end = Game->EnemyList.end();
			for( ; i != end; ++i){
				CEnemy* enemy = dynamic_cast<CEnemy*>(*i);
				if(!(enemy->Vit < 0 || enemy->X < 0 || enemy->Y < 0 || enemy->X > 420 || enemy->Y > 490)){
					Enemy = enemy;
					break;
				}
			}
		}
		else{
			VX = 0.0;
			VY = -8.0;
		}
	}
	else{
		if(Hit(Enemy)){
			Enemy->Vit -= AT;
			Game->State.AddScore(10);
			TaskManager->remove(this);
			return;
		}
		double vx = (Enemy->X - X);
		double vy = (Enemy->Y - Y);
		double l = sqrt(vx * vx + vy * vy);

		VX = 8.0 * vx / l;
		VY = 8.0 * vy / l;

		if(Enemy->Vit < 0 || Enemy->X < 0 || Enemy->Y < 0 || Enemy->X > 420 || Enemy->Y > 490)
			Enemy = NULL;
	}
	
	X += VX;
	Y += VY;

	if(CShot::Out())	TaskManager->remove(this);
}

void CHomingShot::Draw(){
	DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
}

//=======================================================================//

CBeam::CBeam(COption* option)
: CMover(&Game->BeamList, option->X, 10.0, -1.0, option->Y - 5.0, -4.0, 4.0), Option(option), AT(1.0)
{}

void CBeam::Update()
{
	if(!Option){
		TaskManager->remove(this);
		return;
	}

	X = Option->X;
	B = Option->Y - 5.0;
	//“G‚Æ‚Ì“–‚½‚è”»’è
	CTaskManager::iterator i = Game->EnemyList.begin();
	CTaskManager::iterator end = Game->EnemyList.end();
	for(; i!=end; ++i){
		CEnemy* enemy = dynamic_cast<CEnemy*>(*i);

		//“G‚É“–‚½‚Á‚½‚Æ‚«
		if(Hit(enemy)){
			enemy->Vit -= AT;
			Game->State.AddScore(10);
			return;
		}	
	}
	Time++;	
	if(Time > 10) 
		TaskManager->remove(this);
}

void CBeam::Draw(){
	DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
}

//===============================================//

