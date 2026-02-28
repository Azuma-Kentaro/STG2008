#include"Boss.h"
#include"DxLib.h"
#include<cmath>
#include"Bullet.h"
#include"Game.h"
#include"Item.h"
#include"Scene.h"
#include"Const.h"
#include"Laser.h"
#include"Assist.h"
#include"Effect.h"

extern int BossGraph;
extern int White;
extern CGame* Game;
extern int Black;
int Orange = GetColor(255, 64, 32);

//================================================================//
void Make_N_Way(int n, double x, double y, double theta, double speed, double accel, int bulletnum, int colornum);
void Make_N_Circle(int n, double x, double y, double speed, double accel, int bulletnum, int colornum);
void Make_Rand_Circle(int n ,double x, double y, double dir, int theta ,double speed, double bias, double accel, int bulletnum, int colornum);
void Pon_de_Ring(double x, double y, double r, double dir, double speed, double accel, int bulletnum, int graphichandle);
void Spread(int n, double x, double y, double dir, double speed, int theta, double bias, int bulletnum, int graphichandle);

//================================================================//
CBoss::CBoss(double x, double y, double vit, int maxtime)
: CEnemy(x, y, vit, 0, 1), MaxTime(maxtime), MaxVit(vit)
{

}

void CBoss::Draw(){
	DrawFormatString(350, 15, White, "%d.%02d", MaxTime > Time ? (MaxTime - Time) / 60 : 0,  MaxTime > Time ? (MaxTime - Time) % 60 : 0);
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
	DrawFormatString(20, 20, White, "%0f", Vit);
	DrawBox(12, 12, 351 * (Vit / MaxVit), 15, White, TRUE);
}
//===============================================================//
CBossDisplay::CBossDisplay(double x, double y, int maxtime)
: CBoss(x, y, 0.0, maxtime), Start(false)
{}

void CBossDisplay::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
}

//================================================================//
CStageBossMove::CStageBossMove(double x, double y, double tx, double ty, int num)
: CBoss(x, y, 0.0, 0), TX(tx), TY(ty), NextNum(num)
{
	double rad = atan2(ty - y, tx - x);
	VX = 1.0 * cos(rad);
	VY = 1.0 * sin(rad);
	MaxTime = sqrt((tx - x) * (tx - x) + (ty - y) * (ty - y));
}

void CStageBossMove::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
}

//================================================================//
//==========================1面ボス=============================//
//================================================================//
CStage1BossDisplay::CStage1BossDisplay(double x, double y)
: CBossDisplay(x, y, 420)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(1);
}

void CStage1BossDisplay::Update(){

	if(Time < MaxTime){
	X += 0.5;
	Y = 100 + 30 * sin(double(Time) * PI / 180.0) * sin(double(Time++) * PI / 180.0);
	}
	
	else if(Start){
		TaskManager->add(new CStage1Boss1(X, Y));
		TaskManager->remove(this);
	}
}

//================================================================//
CStage1Boss::CStage1Boss(double x, double y, double tx, double ty, int num)
: CStageBossMove(x, y, tx, ty, num)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(1);
}

void CStage1Boss::Update(){
	X += VX;
	Y += VY;
	if(Time >= MaxTime){
		switch(NextNum){
			case 1:
				TaskManager->add(new CStage1Boss1(TX, TY));
				break;
			case 2:
				TaskManager->add(new CStage1Boss2(TX, TY));
				break;
			case 3:
				TaskManager->add(new CStage1Boss3(TX, TY));
				break;
		}
		TaskManager->remove(this);
	}
	Time++;
}

//==============================================================//
CStage1Boss1::CStage1Boss1(double x, double y)
: CBoss(x, y, 1200.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(1);
	Time = -120;
}

void CStage1Boss1::Update(){
	if(Time > 0){
		if(Time % 15 == 0)
			Make_N_Way(1, X, Y, 0.0, 3.0, 0.0, 8, 21); 
		if(Time % 60 == 40)
			Make_N_Way(12, X, Y, 20.0, 1.5, 0.0, 8, 21);
		
		if(Time % 60 == 0){
			Game->BulletList.add(new CTurnBullet(X, Y, 185, 460, 200, 2.5, 0.03, 1.05, 60, 1, 18));
			Game->BulletList.add(new CTurnBullet(X, Y, 225, 460, 340, 2.5, 0.03, 1.05, 60, 1, 19));
			Game->BulletList.add(new CTurnBullet(X, Y, 160, 460, 200, 2.0, 0.02, 1.0, 60, 1, 17));
			Game->BulletList.add(new CTurnBullet(X, Y, 240, 460, 340, 2.0, 0.02, 1.0, 60, 1, 14));
			Game->BulletList.add(new CTurnBullet(X, Y, 125, 460, 200, 1.5, 0.02, 1.0, 60, 1, 16));
			Game->BulletList.add(new CTurnBullet(X, Y, 275, 460, 340, 1.5, 0.02, 1.0, 60, 1, 18));
			Game->BulletList.add(new CTurnBullet(X, Y, 90, 460, 200, 1.0, 0.02, 1.0, 60, 1, 15));
			Game->BulletList.add(new CTurnBullet(X, Y, 310, 460, 340, 1.0, 0.02, 1.0, 60, 1, 20));
			Game->BulletList.add(new CTurnBullet(X, Y, 55, 460, 200, 0.5, 0.02, 1.0, 60, 1, 14));
			Game->BulletList.add(new CTurnBullet(X, Y, 345, 460, 340, 0.5, 0.02, 1.0, 60, 1, 21));
			Game->BulletList.add(new CTurnBullet(X, Y, 20, 460, 200, 0.0, 0.02, 1.0, 60, 1, 13));
			Game->BulletList.add(new CTurnBullet(X, Y, 380, 460, 340, 0.0, 0.02, 1.0, 60, 1, 21));
		}
	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -4; i < 5 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage1Boss2(X, Y));
		TaskManager->remove(this);
	}
	InterSect();
	Time++;
}

//==============================================================//
CStage1Boss2::CStage1Boss2(double x, double y)
: CBoss(x, y, 1000, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(1);
	Time = -120;
}

void CStage1Boss2::Update(){
	if(Time > 0){
		if(Time % 15 == 0)
			Make_N_Way(1, X, Y, 0.0, 3.0, 0.0, 8, 21);
		if(Time % 60 == 40)
			Make_N_Way(12, X, Y, 20, 1.5,0.0, 8, 21);
		CMyShip* MyShip = Game->GetMyShip();
		if(Time % 60 == 0 && MyShip){
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X + 110.0, MyShip->Y, 200, 2.5, 0.03, 2.5, 60, 1, 21));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X - 110.0, MyShip->Y, 340, 2.5, 0.03, 2.5, 60, 1, 13));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X + 90.0, MyShip->Y, 200, 2.0, 0.02, 2.5, 60, 1, 21));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X - 90.0, MyShip->Y, 340, 2.0, 0.02, 2.5, 60, 1, 14));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X + 70.0, MyShip->Y, 200, 1.5, 0.02, 2.5, 60, 1, 20));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X - 70.0, MyShip->Y, 340, 1.5, 0.02, 2.5, 60, 1, 15));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X + 50.0, MyShip->Y, 200, 1.0, 0.02, 2.5, 60, 1, 18));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X - 50.0, MyShip->Y, 340, 1.0, 0.02, 2.5, 60, 1, 16));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X + 30.0, MyShip->Y, 200, 0.5, 0.02, 2.5, 60, 1, 14));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X - 30.0, MyShip->Y, 340, 0.5, 0.02, 2.5, 60, 1, 17));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X, MyShip->Y, 200, 0.0, 0.02, 2.5, 60, 1, 19));
			Game->BulletList.add(new CTurnBullet(X, Y, MyShip->X, MyShip->Y, 340, 0.0, 0.02, 2.5, 60, 1, 18));
		}
	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -8; i < 7 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage1Boss3(X, Y));
		TaskManager->remove(this);
	}
	InterSect();
	Time++;
}

//==============================================================//
CStage1Boss3::CStage1Boss3(double x, double y)
: CBoss(x, y, 20000, 5400)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(1);
	Time = -300;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage1Boss3::Update(){
	if(Time > 0){
		CMyShip* MyShip = Game->GetMyShip();
		if(Time >= 3600  && Time % 60 == 0 && MyShip){
			Game->BulletList.add(new CAimBullet(10.0, 10.0, MyShip->X, MyShip->Y, 0.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CAimBullet(400.0, 10.0, MyShip->X, MyShip->Y, 0.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CAimBullet(400.0, 460.0, MyShip->X, MyShip->Y, 0.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CAimBullet(10.0, 460.0, MyShip->X, MyShip->Y, 0.0, 1.0, 0.0, 1, 21));
		}
		if(Time % 60 == 0){
			Game->BulletList.add(new CDirBullet(10.0, -10.0, 90.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(70.0, 480.0, 270.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(130.0, -10.0, 90.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(190.0, 480.0, 270.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(250.0, -10.0, 90.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(310.0, 480.0, 270.0, 1.0, 0.0, 1, 21));
			Game->BulletList.add(new CDirBullet(370.0, -10.0, 90.0, 1.0, 0.0, 1, 21));


			if(Time >= 1800){
				Game->BulletList.add(new CDirBullet(-10.0, 15.0, 0.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(420.0, 85.0, 180.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(-10.0, 155.0, 0.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(420.0, 225.0, 180.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(-10.0, 295.0, 0.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(420.0, 365.0, 180.0, 1.0, 0.0, 1, 21));
				Game->BulletList.add(new CDirBullet(-10.0, 435.0, 0.0, 1.0, 0.0, 1, 21));
			}
		}	
		if(Time % 300 == 0){
			int x = GetRand(6);
			int y = GetRand(5);

			switch(GetRand(1)){
				case 0:
					X = x * 60 + 40;
					Y = x % 2 ? 490.0 : -20.0;
					SetVX(0.0);
					SetVY( x % 2 ? -10.0 : 10.0);
					break;
				case 1:
					X = y % 2 ? -10.0 : 420;
					Y = y * 70 + 50;
					SetVX(y % 2 ? 8.0 : -8.0);
					SetVY(0.0);
					break;
			}
		}
	}
	//撃破時の処理
	if(Time >= MaxTime){
		Game->EffectList.add(new CBossEndEffect(X, Y));
		//爆発して終了
		Game->Script->Resume();
		TaskManager->remove(this);
	}
	Vit = MaxVit;
	X += VX;
	Y += VY;
	InterSect();
	Time++;
}

//==============================================================//
//==========================2面ボス=============================//
//==============================================================//
CStage2BossDisplay::CStage2BossDisplay(double x, double y)
: CBossDisplay(x, y, 420)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
}

void CStage2BossDisplay::Update(){
	if(Time < MaxTime)
		Y +=0.5;
	else if(Start){
		TaskManager->add(new CStage2Boss1(X, Y));
		TaskManager->remove(this);
	}
	Time++;
}

//============================================================//
CStage2Boss::CStage2Boss(double x, double y, double tx, double ty, int num)
: CStageBossMove(x, y, tx, ty, num)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
}

void CStage2Boss::Update(){
	X += VX;
	Y += VY;
	if(Time >= MaxTime){
		switch(NextNum){
			case 1:
				TaskManager->add(new CStage2Boss1(TX, TY));
				break;
			case 2:
				TaskManager->add(new CStage2Boss2(TX, TY));
				break;
			case 3:
				TaskManager->add(new CStage2Boss3(TX, TY));
				break;
			case 4:
				TaskManager->add(new CStage2Boss4(TX, TY));
		}
		TaskManager->remove(this);
	}
	Time++;
}

//============================================================//
CStage2Boss1::CStage2Boss1(double x, double y)
: CBoss(x, y, 700.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage2Boss1::Update(){
	if(Time > 0){
		switch(Time % 840){
			case 1:
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 45.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 45.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 135.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 135.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 225.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 225.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 315.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 60, -45.0, 315.0, this));
				break;
			case 61:
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 25.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 25.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 115.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 115.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 205.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 205.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 295.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 295.0, this));
				break;
			case 180:
				SetVX(-1.0);
				SetVY(-2.0);
				break;
			case 204:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 228:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 240:
				SetVX(1.0);
				SetVY(2.0);
				break;
			case 252:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 276:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 300:
				SetVX(0.0);
				SetVY(0.0);
				break;
			case 421:
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 25.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 25.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 115.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 115.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 205.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 205.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 295.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 295.0, this));
				break;
			case 481:
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 45.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 45.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 135.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 135.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 225.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 225.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 315.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 60, -45.0, 315.0, this));
				break;
			case 600:
				SetVX(1.0);
				SetVY(-2.0);
				break;
			case 624:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 648:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 660:
				SetVX(-1.0);
				SetVY(2.0);
				break;
			case 672:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 696:
				for(int i = 0; i < 10; i++)
					Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.5 + 0.3 * (double)i, 0.0, 1, 4));
				break;
			case 720:
				SetVX(0.0);
				SetVY(0.0);
				break;
		}
	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -4; i < 5 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage2Boss(X, Y, 205.0, 150.0, 2));
		TaskManager->remove(this);
	}
	X += VX;
	Y += VY;

	InterSect();
	Time++;
}

//===========================================================//
CStage2Boss2::CStage2Boss2(double x, double y)
: CBoss(x, y, 2400.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage2Boss2::Update(){
	if(Time > 0){
		if(Time % 600 == 1){
			for(int i = 0; i < 5; i++)
				Game->EnemyList.add(new CAssist3(20.0 + i * 92.5, 10.0, 90.0, 2.0, 240, this));
			for(int i = 0; i < 5; i++)
				Game->EnemyList.add(new CAssist3(10.0, 20.0 + i * 107.5, 0.0, 1.625, 240, this));
		}
	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -4; i < 5 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage2Boss(X, Y, 205.0, 150.0, 3));
		TaskManager->remove(this);
	}
	X += VX;
	Y += VY;

	InterSect();
	Time++;

}

//===========================================================//
CStage2Boss3::CStage2Boss3(double x, double y)
: CBoss(x, y, 700.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage2Boss3::Update(){
	if(Time > 0){
		int cnt = Time % 840;
		switch(cnt){
			case 1:
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 45.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 45.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 135.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 135.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 225.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, -45.0, 225.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 315.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 60, -45.0, 315.0, this));
				break;
			case 61:
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 25.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 25.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 115.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 115.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 205.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 205.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 295.0, 100, 23));
				Game->EnemyList.add(new CAssist1(X, Y, 100, 65.0, 295.0, this));
				break;
			case 180:
				SetVX(-1.0);
				SetVY(-2.0);
				break;
			case 240:
				SetVX(1.0);
				SetVY(2.0);
				break;
			case 300:
				SetVX(0.0);
				SetVY(0.0);
				break;
			case 421:
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 25.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 25.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 115.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 115.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 205.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 205.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, 65.0, 295.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, 65.0, 295.0, this));
				break;
			case 481:
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 45.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 45.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 135.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 135.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 225.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 100, -45.0, 225.0, this));
				Game->LaserList.add(new CRotaLaser2(X, Y, -45.0, 315.0, 100, 23));
				Game->EnemyList.add(new CAssist2(X, Y, 60, -45.0, 315.0, this));
				break;
			case 600:
				SetVX(1.0);
				SetVY(-2.0);
				break;
			case 660:
				SetVX(-1.0);
				SetVY(2.0);
				break;
			case 720:
				SetVX(0.0);
				SetVY(0.0);
				break;
		}
		if(((cnt > 180 && cnt < 300) || (cnt > 600 && cnt < 720)))
			Game->BulletList.add(new CAimBullet(X, Y, Game->GetMyShip()->X, Game->GetMyShip()->Y, 0.0, 1.0, 0.5, 1, 4));
	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -4; i < 5 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage2Boss(X, Y, 205.0, 150.0, 4));
		TaskManager->remove(this);
	}
	X += VX;
	Y += VY;

	InterSect();
	Time++;
}

//===================================================================//
CStage2Boss4::CStage2Boss4(double x, double y)
: CBoss(x, y, 2000.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(2);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage2Boss4::Update(){
	if(Time == 0){
		Game->EnemyList.add(new CAssist4(45.0, 120.0, this));
		Game->EnemyList.add(new CAssist5(125.0, 150.0, this));
		Game->EnemyList.add(new CAssist6(285.0, 150.0, this));
		Game->EnemyList.add(new CAssist4(365.0, 120.0, this));
	}
	else if(Time > 0){

	}
	else
		Vit = MaxVit;
	//撃破時の処理
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -4; i < 5 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		Game->Script->Resume();
		TaskManager->remove(this);
	}
	X += VX;
	Y += VY;

	InterSect();
	Time++;
}

//==============================================================//
//==========================3面ボス=============================//
//==============================================================//
CStage3BossDisplay::CStage3BossDisplay(double x, double y)
: CBossDisplay(x, y, 415)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
}

void CStage3BossDisplay::Update(){
	if(Time < MaxTime)
		X = 205.0 + 200.0 *cos(double(Time * 5 % 360) / 180.0 * PI);
	else if(Start){
		TaskManager->add(new CStage3Boss1(X, Y));
		TaskManager->remove(this);
	}
	Time++;
}

//==============================================================//
CStage3Boss::CStage3Boss(double x, double y, double tx, double ty, int num)
: CStageBossMove(x, y, tx, ty, num)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
}

void CStage3Boss::Update(){
	X += VX;
	Y += VY;
	if(Time >= MaxTime){
		switch(NextNum){
			case 1:
				TaskManager->add(new CStage3Boss1(TX, TY));
				break;
			case 2:
				TaskManager->add(new CStage3Boss2(TX, TY));
				break;
			case 3:
				TaskManager->add(new CStage3Boss3(TX, TY));
				break;
			case 4:
				TaskManager->add(new CStage3Boss4(TX, TY));
		}
		TaskManager->remove(this);
	}
	Time++;
}

//===========================================================//
CStage3Boss1::CStage3Boss1(double x, double y)
: CBoss(x, y, 500.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage3Boss1::Update(){
	if(Time > 0){
		switch(Time % 150){
			case 1:
				Pon_de_Ring(X, Y, 70.0, 90.0, 1.0, 0.0, 1, 7);
				Pon_de_Ring(X + 20.0, Y -20.0, 90.0, 120.0, 1.0, 0.0, 1, 6);
				Pon_de_Ring(X - 30.0, Y + 10.0, 80.0, 15.0, 1.0, 0.0, 1, 6);
				break;
			case 30:
				Pon_de_Ring(X - 40.0, Y - 20.0, 90.0, 60.0, 1.5, 0.0, 1, 7);
				Pon_de_Ring(X + 100.0, Y + 30.0, 100.0, 115.0, 1.5, 0.0, 1, 6);
				break;
			case 60:
				Pon_de_Ring(X - 100.0, Y + 30.0, 80.0, 80.0, 2.0, 0.0, 1, 7);
				break;
			case 61:
				if(Game->MyShip->X < X)
					SetVX(((10.0 - X) / 2.0) / 60.0);
				else 
					SetVX(((400.0 - X) / 2.0) / 60.0);
				break;
			case 121:
				SetVX(0.0);
				break;
		}
	}
	else
		Vit = MaxVit;
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -8; i < 7 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage3Boss(X, Y, 205.0, 100.0, 2));
		TaskManager->remove(this);
	}
	X += VX;
	Time++;
}

//=========================================================//
CStage3Boss2::CStage3Boss2(double x, double y)
: CBoss(x, y, 1800.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage3Boss2::Update(){
	if(Time > 0){
		switch(Time % 420){
			case 1:
				//チャージ音
				break;
			case 60:
				for(int i = 0; i < 55; i++){
					Game->BulletList.add(new CRefBullet(X, Y, 2.0, (107 + i * 6) % 360, 1, 7));
					Game->BulletList.add(new CRefBullet(X, Y, 1.5, (107 + i * 6) % 360, 1, 7));
					Game->BulletList.add(new CRefBullet(X, Y, 1.0, (107 + i * 6) % 360, 1, 7));
					Game->BulletList.add(new CRefBullet(X, Y, 2.5, (107 + i * 6) % 360, 1, 7));
				}
				break;
		}
	}
	else
		Vit = MaxVit;
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -8; i < 7 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage3Boss(X, Y, 205.0, 100.0, 3));
		TaskManager->remove(this);
	}
	Time++;
}

//=============================================================//
CStage3Boss3::CStage3Boss3(double x, double y)
: CBoss(x, y, 1000.0, 3600)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
	Time = -240;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage3Boss3::Update(){
	if(Time > 0){
		switch(Time % 240){
			case 1:
				//チャージ音
				break;
			case 60:
				TaskManager->add(new CAssist7(X, Y, 60, 359.0, 268.0, this));
				TaskManager->add(new CAssist8(X, Y, 60, -359.0, 192.0, this));
				break;
			case 75:
				TaskManager->add(new CAssist7(X, Y, 60, 359.0, 268.0, this));
				TaskManager->add(new CAssist8(X, Y, 60, -359.0, 192.0, this));
				break;
			case 90:
				TaskManager->add(new CAssist7(X, Y, 60, 359.0, 268.0, this));
				TaskManager->add(new CAssist8(X, Y, 60, -359.0, 192.0, this));
				break;
			case 120:
				if(Game->MyShip->X < X)
					SetVX(((10.0 - X) / 2.0) / 60.0);
				else 
					SetVX(((400.0 - X) / 2.0) / 60.0);
				break;
			case 180:
				SetVX(0.0);
				break;

		}
	}
	else
		Vit = MaxVit;
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -8; i < 7 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		TaskManager->add(new CStage3Boss(X, Y, 205.0, 100.0, 4));
		TaskManager->remove(this);
	}	

	X += VX;
	++Time;
}

//=============================================================//
CStage3Boss4::CStage3Boss4(double x, double y)
: CBoss(x, y, 1400.0, 1800)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(7);
	Time = -480;
	SetVX(0.0);
	SetVY(0.0);
}

void CStage3Boss4::Update(){
	if(Time > 0){
		switch(Time){
			case 1:
				SetVX(-4.0);
				SetVY(-0.5);
				break;
			case 100:
				X = -30.0;
				Y = 100.0;
				SetVX(8.0);
				SetVY(-1.0);
				break;
			case 110:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 115:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 120:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 125:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 130:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 135:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 140:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 145:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 150:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 170:
				X = 430.0;
				Y = 80.0;
				SetVX(-8.0);
				SetVY(-0.5);
				break;
			case 175:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 180:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 185:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 190:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 195:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 200:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 205:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 210:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 215:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 220:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 240:
				X = -30.0;
				Y = 60.0;
				SetVX(9.0);
				SetVY(1.0);
				break;
			case 245:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 250:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 255:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 260:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 265:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 270:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 275:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 280:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 285:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 310:
				X = 430.0;
				Y = 20.0;
				SetVX(-9.0);
				SetVY(2.0);
				break;
			case 315:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 320:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 325:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 330:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 335:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 340:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 345:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 350:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 355:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 370:
				X = -30.0;
				Y = 120.0;
				SetVX(10.0);
				SetVY(0.5);
				break;
			case 375:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 380:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 385:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 390:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 395:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 400:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 405:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 410:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 430:
				X = 430.0;
				Y = 80.0;
				SetVX(-11.0);
				SetVY(-0.5);
				break;
			case 435:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 440:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 445:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 450:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 455:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 460:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 465:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 490:
				X = -30.0;
				Y = 60.0;
				SetVX(15.0);
				SetVY(-0.2);
				break;
			case 493:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 496:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 499:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 502:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 505:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 508:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 511:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 514:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 517:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 530:
				X = 430.0;
				Y = 100.0;
				SetVX(-20.0);
				SetVY(-1.0);
				break;
			case 532:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 534:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 536:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 538:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 540:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 542:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 544:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 546:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 548:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 550:
				X = -30.0;
				Y = 30.0;
				SetVX(25.0);
				SetVY(3.0);
				break;
			case 552:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 554:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 556:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 558:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 560:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 562:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 564:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 570:
				X = 430.0;
				Y = 60.0;
				SetVX(-30.0);
				SetVY(2.0);
				break;
			case 572:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 574:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 576:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 578:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 580:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 582:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 584:
				Spread(3, X, Y, 90.0, -0.3, 20, 0.1, 0, 2);
				break;
			case 590:
				X = -30.0;
				Y = 120.0;
				SetVX(35.0);
				SetVY(-1.0);
				break;
			case 591:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 592:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 593:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 594:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 595:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 596:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 597:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 598:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 599:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 600:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 601:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 602:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 603:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 610:
				X = 430.0;
				Y = 60.0;
				SetVX(-40.0);
				SetVY(2.0);
				break;
			case 611:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 612:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 613:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 614:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 615:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 616:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 617:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 618:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 619:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				break;
			case 620:
				Spread(3, X, Y, 90.0, -0.3, 10, 0.1, 0, 2);
				X = -30.0;
				Y = 20.0;
				break;
		}
		if(Time > 625 && Time % 15 == 0){
			Game->LaserList.add(new CSLaser(GetRand(1) ? -30 : 430, 0.0, 8.0, GetRand(1) ? GetRand(20) : 180 - GetRand(20), 22));
			Spread(6, 60 + GetRand(40) - 30,  60 + GetRand(40) - 30, 90.0, -0.3, 80, 0.1, 0, 2);
			Spread(6, 200 + GetRand(40) - 30, 60 + GetRand(40) - 30, 90.0, -0.3, 80, 0.1, 0, 2);
			Spread(6, 350 + GetRand(40) - 30, 60 + GetRand(40) - 30, 90.0, -0.3, 80, 0.1, 0, 2);
		}
	}
	if(Vit <= 0 || Time >= MaxTime){
		for(int i = -8; i < 7 && Time != 0; i++)
			Game->ItemList.add(new CSPowerItem(X + i * 15, Y));
		Game->EffectList.add(new CBossEndEffect(X, Y));
		Game->Script->Resume();
		TaskManager->remove(this);
	}
	Vit = MaxVit;
	X += VX;
	Y += VY;
	++Time;	
}


