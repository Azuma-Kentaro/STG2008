#include"Enemy.h"
#include"DxLib.h"
#include"Game.h"
#include"Bullet.h"
#include"MyShip.h"
#include"Item.h"
#include"State.h"
#include<cmath>
#include"Laser.h"
#include "Collision.h"
#include"Const.h"
extern CGame* Game;
extern int White;
extern int Black;

//==================================================//
void Make_N_Way(int n, double x, double y, double theta, double speed, double accel, int bulletnum, int graphichandle);
void Make_N_Circle(int n, double x, double y, double speed, double accel, int bulletnum, int graphichandle);
void Make_Rand_Circle(int n ,double x, double y, double dir, int theta ,double speed, double bias, double accel, int bulletnum, int graphichandle);
void Spread(int n, double x, double y, double dir, double speed, int theta, double bias, int bulletnum, int graphichandle);
void Pon_de_Ring(double x, double y, double r, double dir, double speed, double accel, int bulletnum, int graphichandle);
//==================================================//
CEnemy::CEnemy(double x, double y, double vit, int score, int num)
: CMover(&Game->EnemyList, x, y), Vit(vit), Score(score)
{
	switch(num){
		case 0:
			SetArea(0.0, 0.0, 0.0, 0.0);
			break;
		case 1:
			SetArea(-6.0, 6.0, -6.0, 6.0);
			break;
		default:
			SetArea(-4.0, 4.0, -4.0, 4.0);
			break;
	}
}

void CEnemy::InterSect(){
	//ìñÇΩÇËîªíËèàóù
	CMyShip* MyShip = Game->GetMyShip();
	if(MyShip){
		double a1x, a1y, a2x,a2y, b1x, b1y, b2x, b2y;
		a1x = this->X;
		a1y = this->Y;
		a2x = this->X + this->VX;
		a2y = this->Y + this->VY;
		b1x = MyShip->X + MyShip->L + this->L;
		b1y = MyShip->Y + MyShip->T + this->T;
		b2x = MyShip->X + MyShip->R + this->R;
		b2y = MyShip->Y + MyShip->B + this->B;

		//åç∑îªíËÅiÇ∑ÇËî≤ÇØñhé~Åj
		if( (Clock_Direction(a1x, a1y, a2x, a2y, b1x, b1y)
				*Clock_Direction(a1x, a1y, a2x, a2y, b2x, b2y) < 0
	   
		  && Clock_Direction(b1x, b1y, b2x, b2y, a1x, a2y)
		    *Clock_Direction(b1x, b1y, b2x, b2y, a2x, a2y) < 0)
	
		 || (Clock_Direction(a1x, a1y, a2x, a2y, b2x, b1y)
				*Clock_Direction(a1x, a1y, a2x, a2y, b1x, b2y) < 0

		  && Clock_Direction(b2x, b1y, b1x, b2y, a1x, a1y)
				*Clock_Direction(b2x, b1y, b1x, b2y, a2x, a2y) < 0))
		{
			MyShip->DecVit();
		}
	//í èÌîªíË
		else if(Hit(MyShip)){
			MyShip->DecVit();			
		}
	}
}

bool CEnemy::Out(){
	return X < -100 || X > 640 ||
		   Y < -50 || Y > 500;
}

void CEnemy::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, 0.0, GraphicHandle, TRUE);
	DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
}

//====================================================//
CSmallEnemy::CSmallEnemy(double x, double y, double vit, int score, int num)
:	CEnemy(x, y, vit, score, num)
{}

void CSmallEnemy::Update()
{
	if(Vit <= 0){
		Game->State.AddScore(Score);
		TaskManager->remove(this);
		return;
	}
	InterSect();
	if(Out()) TaskManager->remove(this);
}

//======================================================//
CEnemyL1::CEnemyL1(double x, double y)
:	CSmallEnemy(x, y, 18, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(0.0);
	SetVY(2.0);
	SetAX(0.0);
	SetAY(-0.01);
}

void CEnemyL1::Update(){
	switch(Time){
		case 61: 
			SetVY(0.0), SetAY(0.0);
			break;
		case 120:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 135:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 150:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 165:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 180:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 195:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 210:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 225:
			Make_N_Way(3, X, Y, 30, 2.0, 0.0, 1, 4);
			break;
		case 300:
			SetVY(-1.0);
			break;
	}

	Y += VY;
	VY += AY;

	Time++;
	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}

	CSmallEnemy::Update();
}

//======================================================//
CEnemyL2::CEnemyL2(double x, double y)
:	CSmallEnemy(x, y, 45, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(0.0);
	SetVY(0.5);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL2::Update(){
	switch(Time){
		case 20:
			Make_N_Circle(80, X, Y, 1.5, 0.0, 3, 12);
			break;
		case 220:
			Make_N_Circle(69, X, Y, 1.5, 0.0, 3, 12);
			break;
		case 420:
			Make_N_Circle(42, X, Y, 1.5, 0.0, 3, 12);
			break;
	}

	Y += VY;
	VY += AY;

	if(Vit <= 0){
		Game->ItemList.add(new CSPowerItem(X + 8.0, Y));
		Game->ItemList.add(new CSPowerItem(X - 8.0, Y));
	}

	Time++;
	CSmallEnemy::Update();
}

//========================================================//
CEnemyL3::CEnemyL3(double x, double y)
:	CSmallEnemy(x, y, 21, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(1.0);
	SetVY(0.0);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL3::Update(){
	
	if(Time >= 40 && Time % 40 == 0){
		for(int i = 0; i < 10; i++) 
			Game->BulletList.add(new CDirBullet(X, Y, 90.0, 1.0, 0.01 * (double)i, 1, 4));
	}
	X += VX;
	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}
	Time++;
	
	CSmallEnemy::Update();
}

//==========================================================//
CEnemyL4::CEnemyL4(double x, double y)
:	CSmallEnemy(x, y, 21, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(-1.0);
	SetVY(0.0);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL4::Update(){
	if(Time >= 40 && Time % 40 == 0){
		for(int i = 0; i < 10; i++) 
			Game->BulletList.add(new CDirBullet(X, Y, 90.0, 1.0, 0.01 * i, 1, 5));
	}
	X += VX;

	Time++;
	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}
	CSmallEnemy::Update();
}

//==========================================================//
CEnemyL5::CEnemyL5(double x, double y)
:	CSmallEnemy(x, y, 30, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(1.4);
	SetVY(-12.3);
	SetAX(0.0);
	SetAY(0.18);
}

void CEnemyL5::Update(){
	switch(Time){
		case 61:
			SetVX(0.0), SetVY(0.0), SetAY(0.0);
			break;
		case 120:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 1.0, 0.5, 0.0, 1, 4);
			break;
		case 121:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 2.0, 1.0, 0.0, 1, 4);
			break;
		case 122:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 3.0, 2.0, 0.0, 1, 4);
			break;
		case 130:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 3.0, 2.0, 0.0, 1, 4);
			break;
		case 181:
			SetVX(1.5), SetVY(0.3);
			break;
	}
	X += VX;
	Y += VY;
	VY += AY;

	if(Vit <= 0){
		Game->ItemList.add(new CSPowerItem(X + 8.0, Y));
		Game->ItemList.add(new CSPowerItem(X - 8.0, Y));
	}

	Time++;
	
	CSmallEnemy::Update();
}
//==========================================================//

CEnemyL6::CEnemyL6(double x, double y)
:	CSmallEnemy(x, y, 30, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(-1.4);
	SetVY(-12.3);
	SetAX(0.0);
	SetAY(0.18);
}

void CEnemyL6::Update(){
	switch(Time){
		case 61:
			SetVX(0.0), SetVY(0.0), SetAY(0.0);
			break;
		case 120:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 1.0, 0.5, 0.0, 1, 5);
			break;
		case 121:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 2.0, 1.0, 0.0, 1, 5);
			break;
		case 122:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 3.0, 2.0, 0.0, 1, 5);
			break;
		case 130:
			Make_Rand_Circle(5, X, Y, 90.0, 50, 3.0, 2.0, 0.0, 1, 5);
			break;

		case 181:
			SetVX(-1.5), SetVY(0.3);
			break;
	}
	X += VX;
	Y += VY;
	VY += AY;

	if(Vit <= 0){
		Game->ItemList.add(new CSPowerItem(X + 8.0, Y));
		Game->ItemList.add(new CSPowerItem(X - 8.0, Y));
	}

	Time++;
	
	CSmallEnemy::Update();
}
//==========================================================//

CEnemyL7::CEnemyL7(double x, double y)
:	CSmallEnemy(x, y, 30, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(1.5);
	SetVY(15.3);
	SetAX(0.0);
	SetAY(-0.25);
}

void CEnemyL7::Update(){
	switch(Time){
		case 61:
			SetVX(0.0), SetVY(0.0), SetAY(0.0);
			break;
		case 70:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 90:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 110:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 130:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 150:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;

		case 181:
			SetVX(1.5), SetVY(-0.5);
			break;
	}
	X += VX;
	Y += VY;
	VY += AY;

	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}

	Time++;
	
	CSmallEnemy::Update();
}
//==========================================================//

CEnemyL8::CEnemyL8(double x, double y)
:	CSmallEnemy(x, y, 30, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(-1.5);
	SetVY(15.3);
	SetAX(0.0);
	SetAY(-0.25);
}

void CEnemyL8::Update(){
	
	switch(Time){
		case 61:
			SetVX(0.0), SetVY(0.0), SetAY(0.0);
			break;
		case 70:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 90:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 110:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 130:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 150:
			Make_N_Way(3, X, Y, 30, 1.0, 0.0, 3, 12);
			break;
		case 181:
			SetVX(-1.5), SetVY(-0.5);
			break;
	}

	X += VX;
	Y += VY;
	VY += AY;

	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}

	Time++;
	
	CSmallEnemy::Update();
}
//==========================================================//

CEnemyL9::CEnemyL9(double x, double y,int wait)
:	CSmallEnemy(x, y, 30, 50, 1), Wait(wait), Stop(wait)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(0.0);
	SetVY(2.0);
	SetAX(0.0);
	SetAY(0.0);
}

CEnemy* CEnemyL9::NEW(double x, double y){
	for(int i = 0; i < 26; i++)
		Game->EnemyList.add(new CEnemyL9(x, y, i * 30));
	return new CEnemyL9(x, y, 26 * 30);
}

void CEnemyL9::Update(){
	if(Time + Stop == 832){
		SetVX(0.0);
		SetVY(0.0);
		Make_N_Way(1, X, Y, 0.0, 0.5, 0.0, 3, 12);
		Time = 900;
	}

	
	if(Wait > 0){
		Wait--;
	}
	else if(Time + Stop < 832){
		if(Time == 230){
			SetVX(2.0);
			SetVY(0.0);
			Make_N_Way(1, X, Y, 0.0, 3.0, 0.0, 3, 12);
		}
		if(Time == 420){
			SetVX(0.0);
			SetVY(-2.0);
			Make_N_Way(1, X, Y, 0.0, 3.0, 0.0, 3, 12);
		}
		if(Time == 642){
			SetVX(-2.0);
			SetVY(0.0);
			Make_N_Way(1, X, Y, 0.0, 3.0, 0.0, 3, 12);
		}
		X += VX;
		Y += VY;
		Time++;
	}	

	if(Time >= 900){
		X += VX;
		Y += VY;
		Time++;
	}
	
	if(Time == 1200){
		CMyShip* MyShip = Game->GetMyShip();
		if(MyShip){
			double vx, vy, l;

			vx = (MyShip->X - X);
			vy = (MyShip->Y - Y);
			l = sqrt(vx * vx + vy * vy);

			SetVX(vx / l * 2.0);
			SetVY(vy / l * 2.0);
		}

		else{
			double vx, vy, l;

			vx = (205.0 - X);
			vy = (235.0 - Y);
			l = sqrt(vx * vx + vy * vy);

			SetVX(vx / l * 2.0);
			SetVY(vy / l * 2.0);
		}
	}

	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}

	CSmallEnemy::Update();
}

//==============================================================//
CEnemyL10::CEnemyL10(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(0.0);
	SetVY(0.5);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL10::Update()
{
	if(Vit <= 0){
		Make_Rand_Circle(10, X, Y, 90, 10, -1.0, 0.5, 0.01, 0, 1);
		Make_Rand_Circle(10, X, Y, 50, 20, -1.5, 0.5, 0.01, 0, 1);
		Make_Rand_Circle(10, X, Y, 130, 20, -1.5, 0.5, 0.01, 0, 1);
		Game->ItemList.add(new CSPowerItem(X, Y));
	}
	Y += VY;
	CSmallEnemy::Update();
}
//==========================================================//
CEnemyL11::CEnemyL11(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(0.0);
	SetVY(0.5);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL11::Update(){
	if(Vit <= 0){
		Game->BulletList.add(new CDirBullet(X, Y, 90.0, 0.04, 0.01, 2, 8));
		Game->ItemList.add(new CSPowerItem(X, Y));
	}
	Y += VY;
	CSmallEnemy::Update();
}
//=============================================================//
CEnemyL12::CEnemyL12(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(1.0);
	SetVY(0.0);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL12::Update(){
	if(Time % 30 == 0){
		Game->BulletList.add(new CDirBullet(X, Y, 0.0, 3.5, 0.0, 1, 5));
		Game->BulletList.add(new CDirBullet(X, Y, 90.0, 1.5, 0.0, 1, 4));
	}
	Time++;
	X += VX;
	CSmallEnemy::Update();
}

//=============================================================//
CEnemyL13::CEnemyL13(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetVX(-1.0);
	SetVY(0.0);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL13::Update(){
	if(Time % 30 == 0){
		Game->BulletList.add(new CDirBullet(X, Y, 180.0, 3.5, 0.0, 1, 5));
		Game->BulletList.add(new CDirBullet(X, Y, 90.0, 1.5, 0.0, 1, 4));
	}
	Time++;
	X += VX;
	CSmallEnemy::Update();
}
//===============================================================//
CEnemyL14::CEnemyL14(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetArea(-15.0, 15.0, -15.0, 15.0);
	SetVX(0.0);
	SetVY(0.5);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL14::Update(){
	
	Y += VY;
	if(Vit <= 0){
		Game->ItemList.add(new CScoreItem(X + 8.0, Y));
		Game->ItemList.add(new CScoreItem(X - 8.0, Y));
	}
	CSmallEnemy::Update();
}
//========================================================//
CEnemyL15::CEnemyL15(double x, double y)
: CSmallEnemy(x, y, 20.0, 50, 1)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(0);
	SetArea(-15.0, 15.0, -15.0, 15.0);
	SetVX(0.0);
	SetVY(0.5);
	SetAX(0.0);
	SetAY(0.0);
}

void CEnemyL15::Update(){
	Y += VY;
	if(Vit <= 0){
		Game->BulletList.add(new CDirBullet(X - 11.5, Y, 90.0, 0.4, 0.0, 2, 8));
		Game->BulletList.add(new CDirBullet(X + 11.5, Y, 90.0, 0.4, 0.0, 2, 8));
		Game->ItemList.add(new CSPowerItem(X, Y));
	}
	CSmallEnemy::Update();
}






//à»â∫ä»íPÇ»íeñãê∂ê¨ÇÃä÷êî

//n-way
//n:å¬êî dir : ÉYÉå(ìxêî) theta : íeÇ∆íeÇÃä‘äu(ìxêî)
void Make_N_Way(int n, double x, double y, double theta, double speed, double accel, int bulletnum, int graphichandle)
{
	double dir = n % 2 ? (-n / 2) * theta : (-n / 2 + 0.5) * theta;
	CMyShip* MyShip = Game->GetMyShip();
	for(int i = 0; i < n && MyShip; i++, dir += theta)
		Game->BulletList.add(new CAimBullet(x, y, MyShip->X, MyShip->Y, dir, speed, accel, bulletnum, graphichandle));
}

//n-â~å`íe(ÉvÉåÉCÉÑÅ[àÀë∂)
void Make_N_Circle(int n, double x, double y, double speed, double accel, int bulletnum, int graphichandle)
{
	double interval = 360.0 / n;
	double dir = n % 2 ? 0.0 : interval / 2;
	CMyShip* MyShip = Game->GetMyShip();
	for(int i = 0; i < n && MyShip; i++, dir += interval)
		Game->BulletList.add(new CAimBullet(x, y, MyShip->X, MyShip->Y, dir, speed, accel, bulletnum, graphichandle));
}

//ÇŒÇÁÇ‹Ç´íe
//dir : é≤Ç∆Ç»ÇÈäpìx theta: é≤Ç©ÇÁÇÃÉYÉå
void Make_Rand_Circle(int n ,double x, double y, double dir, int theta ,double speed, double bias, double accel, int bulletnum, int graphichandle)
{
	for(int i = 0; i < n; i++)
		Game->BulletList.add(new CDirBullet(x, y,
			dir + (double)GetRand(theta * 2) - theta, speed + (double)GetRand(bias * 2) - bias,
			accel, bulletnum, graphichandle));
}

void Spread(int n, double x, double y, double dir, double speed, int theta, double bias, int bulletnum, int graphichandle)
{
	for(int i = 0; i < n; i++)
		Game->BulletList.add(new CDirBullet(x, y, dir + (double)GetRand(theta * 2) - theta, speed + (double)GetRand(bias * 2) - bias, 0.0, 0.005, bulletnum, graphichandle));
}

void Pon_de_Ring(double x, double y, double r, double dir, double speed, double accel, int bulletnum, int graphichandle)
{
	for(int i = 0; i < 10; i++)
		Game->BulletList.add(new CDirBullet(x + r * cos(double(i * 36) / 180.0 * PI), y + r * sin(double(i * 36) / 180.0 * PI), dir, speed, accel, bulletnum, graphichandle));

}

