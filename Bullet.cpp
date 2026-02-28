#include"Bullet.h"
#include"DxLib.h"
#include<cmath>
#include"Game.h"
#include"MyShip.h"
#include"Collision.h"
#include"Const.h"
#include<cassert>
#include<cstddef>

extern int White;
extern int Black;
extern int Bullet[10][4];
extern CGame* Game;

//=========================================================//
void Make_N_Circle(int n, double x, double y, double speed, double accel, int bulletnum, int graphichandle);
//=========================================================//
bool CMover::Out(){
	return X < -50 || X > 640 ||
		   Y < -50 || Y > 540;
}

//===============CBullet======================================//
//コンストラクタ
CBullet::CBullet(double x, double y, double dir, int bulletnum, int graphichandle)
: CMover(&Game->BulletList, x, y), Dir(dir)
{
	GraphicHandle = Game->Resource.GetBulletGraphicHandle(graphichandle);
	switch(bulletnum){
		case 0:
			SetArea(-1.5, 1.5, -1.5, 1.5);
			break;
		case 1:
			SetArea(-3.0, 3.0, -3.0, 3.0);
			break;
		case 2:
			SetArea(-10.0, 10.0, -10.0, 10.0);
			break;
		case 3:
			SetArea(-2.0, 2.0, -2.0, 2.0);
			break;
		default:
			SetArea(-3.0, 3.0, -3.0, 3.0);
			break;
	}
}

//存在可能範囲
bool CBullet::Out(){
	return X < -50 || X > 600 ||
		   Y < -50 || Y > 480;
}


//移動
void CBullet::Update(){
	//当たり判定処理
	if(CMyShip* MyShip = Game->GetMyShip()){
		//交差判定（すり抜け防止）
		if((Clock_Direction(X, Y, X + VX, Y + VY, MyShip->X + MyShip->L + L, MyShip->Y + MyShip->T + T)
		  *Clock_Direction(X, Y, X + VX, Y + VY, MyShip->X + MyShip->R + R, MyShip->Y + MyShip->B + B) < 0
	   
		  && Clock_Direction(MyShip->X + MyShip->L + L, MyShip->Y + MyShip->T + T, MyShip->X + MyShip->R + R, MyShip->Y + MyShip->B + B, X, Y)
		    *Clock_Direction(MyShip->X + MyShip->L + L, MyShip->Y + MyShip->T + T, MyShip->X + MyShip->R + R, MyShip->Y + MyShip->B + B, X + VX, Y + VY) < 0)
	
		 || (Clock_Direction(X, Y, X + VX, Y + VY, MyShip->X + MyShip->R + R, MyShip->Y + MyShip->T + T)
	        *Clock_Direction(X, Y, X + VX, Y + VY, MyShip->X + MyShip->L + L, MyShip->Y + MyShip->B + B) < 0

		  && Clock_Direction(MyShip->X + MyShip->R + R, MyShip->Y + MyShip->T + T, MyShip->X + MyShip->L + L, MyShip->Y + MyShip->B + B, X, Y)
		    *Clock_Direction(MyShip->X + MyShip->R + R, MyShip->Y + MyShip->T + T, MyShip->X + MyShip->L + L, MyShip->Y + MyShip->B + B, X + VX, Y + VY) < 0))
		{
			MyShip->DecVit();
			TaskManager->remove(this);
			return;
		}
	//通常判定
		else if(Hit(MyShip)){
			MyShip->DecVit();
			TaskManager->remove(this);
			return;
		}
	}
	if(Out()) TaskManager->remove(this);
}

//描画
void CBullet::Draw(){
	DrawRotaGraph((int)X, (int)Y, 1.0, Rad, GraphicHandle, TRUE);
	//DrawBox((int)(X + L), (int)(Y + T), (int)(X + R + 1.0), (int)(Y + B), White, TRUE);
}

//=========== CDirBullet=================================//
//コンストラクタ dir：度数法
CDirBullet::CDirBullet(double x, double y, double dir, double speed, double accel, int bulletnum, int graphichandle)
: CBullet(x, y, dir, bulletnum, graphichandle)
{
	Rad = dir / 180.0 * PI;
	double c = cos(Rad);
	double s = sin(Rad);

	VX = speed * c;
	VY = speed * s;

	AX = accel * c;
	AY = accel * s;

}

CDirBullet::CDirBullet(double x, double y, double dir, double speed, double ax, double ay, int bulletnum, int graphichandle)
: CBullet(x, y, dir, bulletnum, graphichandle)
{
	Rad = dir / 180.0 * PI;
	double c = cos(Rad);
	double s = sin(Rad);

	VX = speed * c;
	VY = speed * s;

	AX = ax;
	AY = ay;
}


//移動
void CDirBullet::Update(){
	CBullet::Update();
	X += VX;
	Y += VY;
	VX += AX;
	VY += AY;
}

//========CAimBullet=================================//
//コンストラクタ
CAimBullet::CAimBullet(double fx, double fy, double tx, double ty, double dir, double spd, double accel, int bulletnum, int graphichandle)
: CBullet(fx, fy, dir, bulletnum, graphichandle)
{
	Rad = (atan2(ty - fy, tx - fx) + (dir * PI / 180.0));
	double c = cos(Rad),	s = sin(Rad);

	VX = spd * c;
	VY = spd * s;

	AX = accel * c;
	AY = accel * s;
}

//移動
void CAimBullet::Update(){
	CBullet::Update();
	X += VX;
	Y += VY;
	VX += AX;
	VY += AY;
}
//==========================================================//

CSplitBullet::CSplitBullet(double x, double y, double dir, double speed, double accel, int bulletnum, int graphichandle, int time)
: CBullet(x, y, dir, bulletnum, graphichandle)
{
	Time = time;
	Rad = dir / 180.0 * PI;
	double c = cos(Rad);
	double s = sin(Rad);

	VX = speed * c;
	VY = speed * s;

	AX = accel * c;
	AY = accel * s;
}

void CSplitBullet::Update(){
	CBullet::Update();
	X += VX;
	Y += VY;

	VX += AX;
	VY += AY;

	//一定時間経過で分裂
	Time--;
	if(Time == 0){
		for(int i = 0; i < 3; i++){
//			new CDirBullet(X, Y, (double)(80 + i * 10), 1.0f, 0.0f, 2);
		}

		TaskManager->remove(this);
		return;
	}

}

//==========================================================//
CTurnBullet::CTurnBullet(double x, double y, double tx, double ty, double dir, double speed, double accel, double speed2,int time, int bulletnum, int graphichandle)
: CBullet(x, y, dir, bulletnum, graphichandle), Speed(speed2), TX(tx), TY(ty)
{
	Time = time;
	Rad = dir / 180.0 * PI;
	double c = cos(Rad);
	double s = sin(Rad);

	VX = speed * c;
	VY = speed * s;

	AX = accel * c;
	AY = accel * s;
}

void CTurnBullet::Update(){
	CBullet::Update();
	X += VX;
	Y += VY;
	VX += AX;
	VY += AY;

	Time--;

	if(Time == 0){
		 Rad = atan2(TY - Y, TX - X);
		 VX = Speed * cos(Rad);
		 VY = Speed * sin(Rad);
		 AX = 0.0f;
		 AY = 0.0f;
	}
}

//==============================================================//
CFreqBullet::CFreqBullet(double x, double y, double vx, double vy, int maxtime, int bulletnum, int graphichandle)
: CBullet(x, y, 0.0, bulletnum, graphichandle), MaxTime(maxtime), CX(x), CY(y)
{
	Rad = 0;
	VX = vx;
	VY = vy;
}

void CFreqBullet::Update(){
	CBullet::Update();
	if(Time < MaxTime){
		if(VX)
			X = CX + 30 * sin(VX * (double)Time * PI / 180.0);
		if(VY)
			Y = CY + 20 * sin(VY * (double)Time * PI / 180.0);
	}
	else{
		if(VX)
			Make_N_Circle(6, X, Y, 1.0, 0.0, 1, 5);  
		else
			Make_N_Circle(5, X, Y, 1.0, 0.0, 1, 4);
		TaskManager->remove(this);
	}
	Time++;
}

//===============================================================//
CRefBullet::CRefBullet(double x, double y, double speed, double dir, int bulletnum, int graphichandle)
: CBullet(x, y, dir, bulletnum, graphichandle)
{
	Rad = dir / 180.0 * PI;
	double c = cos(Rad);
	double s = sin(Rad);

	VX = speed * c;
	VY = speed * s;

	AX = 0.0;
	AY = 0.0;
}

void CRefBullet::Update(){
	CBullet::Update();
	X += VX;
	Y += VY;
	VX += AX;
	VY += AY;

	if(X < 10.0 || X > 400.0){
		VX = -VX;
		if(VX < 0)
			AX = 0.01;
		else
			AX = -0.01;
		MaxTime = - (VX / AX);
	}
	if(Y < 10.0){
		VY = -VY;
		AY = -0.01;
		MaxTime = - (VY / AY);
	}

	if(MaxTime > 0){
		MaxTime--;
		if(MaxTime == 0){
			TaskManager->remove(this);
			TaskManager->add(new CDirBullet(X, Y, 90.0 + GetRand(20) - 10, 2.0 + (GetRand(20) - 10) / 10.0, 0.0001, 1, 7));
		}
	}
}






