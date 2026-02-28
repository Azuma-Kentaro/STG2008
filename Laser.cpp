#include"Laser.h"
#include"Game.h"
#include"MyShip.h"
#include<cmath>
#include"DxLib.h"
#include"Const.h"
extern CGame* Game;
extern int White;
extern int Black;
extern int filter;	//Game Over用の画像
//======================================================//
CLaser::CLaser(double x, double y, double dir, double speed, double wide, double length)
: CMover(&Game->LaserList, x, y), Dir(dir), Wide(wide), Length(length)
{
	Rad = (double)(dir / 180.0 * PI);
	double c = cos(Rad);
	double s = sin(Rad);
	EX = X - (Length * c / 2.0);
	EY = Y - (Length * s / 2.0);
	SX = X + (Length * c / 2.0);
	SY = Y + (Length * s / 2.0);
	VX = speed * c;
	VY = speed * s;
	switch(int(dir / 90) % 4){
		case 0:
			DX = wide * s;
			DY = wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 1:
			DX = wide * s;
			DY = -(wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 2:
			DX = -(wide * s);
			DY = -(wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			T = Length * s - DY;
			B = -T;
			break;
		case 3:
			DX = -(wide * s);
			DY = wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			T = Length * s - DY;
			B = -T;
			break;
	}
}

void CLaser::InterSect(){
	CMyShip* MyShip = Game->GetMyShip();
	if(Hit(MyShip)){
		double dx1 = (EX - SX);
		double dy1 = (EY - SY);

		double dx2 = (MyShip->X - SX);
		double dy2 = (MyShip->Y - SY);
		//dist : 距離の二乗
		double dist = ((dx1 * dy2) - (dy1 * dx2)) * ((dx1 * dy2) - (dy1 * dx2)) / ((dx1 * dx1) + (dy1 * dy1));
		//中心からWide以内が当たり判定
		if(dist < Wide * Wide)
			MyShip->DecVit();
	}
}

void CLaser::Draw(){
//	DrawBox(int(X + L), int(Y + T), int(X + R) + 1, int(Y + B) + 1, White, TRUE);
	DrawRotaGraph(X, Y, 1.0, Rad, GraphicHandle, TRUE);
//	DrawModiGraph((SX - DX), (SY + DY), (SX + DX) + 1, (SY - DY), (EX + DX) + 1, (EY - DY) + 1, (EX - DX), (EY + DY) + 1, filter, TRUE);
//	DrawLine((int)EX, (int)EY, (int)SX, (int)SY, Black);
}

//=====================================================//

CSLaser::CSLaser(double x, double y, double speed, double dir, int graphichandle)
: CLaser(x, y, dir, speed, 3.0, 100)
{
	GraphicHandle = Game->Resource.GetBulletGraphicHandle(graphichandle);
}

void CSLaser::Update(){
	X += VX;
	Y += VY;
	SX += VX;
	SY += VY;
	EX += VX;
	EY += VY;
	InterSect();
}

//=======================================================================//
CRotaLaser1::CRotaLaser1(double x, double y, double todir, double dir, int maxtime, int graphichandle)
: CLaser(x, y, dir, 0.0, 9.0, 300), CX(x), CY(y), MaxTime(maxtime), ToDir(todir), BaseDir(dir)
{
	GraphicHandle = graphichandle;
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	SX = CX + 300 * c;
	SY = CY + 300 * s;

	EX = CX + 100 * c;
	EY = CY + 100 * s;

	X = (SX + EX) / 2.0;
	Y = (SY + EY) / 2.0;
}

void CRotaLaser1::Update(){
	double c = cos(Rad);
	double s = sin(Rad);
	SX = CX + 300 * c;
	SY = CY + 300 * s;

	EX = CX + 100 * c;
	EY = CY + 100 * s;

	X = (SX + EX) / 2.0;
	Y = (SY + EY) / 2.0;
	switch(int(Dir / 90) % 4){
		case 0:
			DX = Wide * s;
			DY = Wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 1:
			DX = Wide * s;
			DY = -(Wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 2:
			DX = -(Wide * s);
			DY = -(Wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			T = Length * s - DY;
			B = -T;
			break;
		case 3:
			DX = -(Wide * s);
			DY = Wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			T = Length * s - DY;
			B = -T;
			break;
	}	

	InterSect();

	//角度の更新
	if(Time < MaxTime){
	Dir = BaseDir + ((2 * ToDir * Time) / MaxTime - (ToDir * Time * Time) / (MaxTime * MaxTime));
	Rad = BaseRad + ((2 * ToRad * Time) / MaxTime - (ToRad * Time * Time) / (MaxTime * MaxTime));
	}

	if(Time > (MaxTime / 2) && Wide > 0 && Time % 3 == 0)
		Wide--;
	if(Wide == 1){
		TaskManager->remove(this);
		return;
	}
	Time++;
}

void CRotaLaser1::Draw(){
//	DrawBox(int(X + L), int(Y + T), int(X + R) + 1, int(Y + B) + 1, White, TRUE);
	DrawRotaGraph2(CX, CY, 0, 15, 1.0, Rad, Game->Resource.GetBulletGraphicHandle(GraphicHandle + (Wide / 2)), TRUE);
//	DrawModiGraph((SX - DX), (SY + DY), (SX + DX) + 1, (SY - DY), (EX + DX) + 1, (EY - DY) + 1, (EX - DX), (EY + DY) + 1, filter, TRUE);
//	DrawLine((int)EX, (int)EY, (int)SX, (int)SY, Black);
}

//=====================================================================//
CRotaLaser2::CRotaLaser2(double x, double y, double todir, double dir, int maxtime, int graphichandle)
: CLaser(x, y, dir, 0.0, 9.0, 300), CX(x), CY(y), MaxTime(maxtime), ToDir(todir), BaseDir(dir)
{
	GraphicHandle = graphichandle;
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	SX = CX + 300 * c;
	SY = CY + 300 * s;

	EX = CX + 100 * c;
	EY = CY + 100 * s;

	X = (SX + EX) / 2.0;
	Y = (SY + EY) / 2.0;
}

void CRotaLaser2::Update(){
	double c = cos(Rad);
	double s = sin(Rad);
	SX = CX + 300 * c;
	SY = CY + 300 * s;

	EX = CX + 100 * c;
	EY = CY + 100 * s;

	X = (SX + EX) / 2.0;
	Y = (SY + EY) / 2.0;
	switch(int(Dir / 90) % 4){
		case 0:
			DX = Wide * s;
			DY = Wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 1:
			DX = Wide * s;
			DY = -(Wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			B = Length * s / 2.0 + DY;
			T = -B;
			break;
		case 2:
			DX = -(Wide * s);
			DY = -(Wide * c);
			L = Length * c / 2.0 - DX;
			R = -L;
			T = Length * s - DY;
			B = -T;
			break;
		case 3:
			DX = -(Wide * s);
			DY = Wide * c;
			R = Length * c / 2.0 + DX;
			L = -R;
			T = Length * s - DY;
			B = -T;
			break;
	}
	InterSect();
	//角度の更新
	if(Time < MaxTime){
	Dir = BaseDir + ((1 * ToDir * Time) / MaxTime);
	Rad = BaseRad + ((1 * ToRad * Time) / MaxTime);
	}
	if(Time > (MaxTime * 3 / 4) && Wide > 0 && Time % 3 == 0)
		Wide--;
	if(Wide == 1){
		TaskManager->remove(this);
		return;
	}
	Time++;
}

void CRotaLaser2::Draw(){
//	DrawBox(int(X + L), int(Y + T), int(X + R) + 1, int(Y + B) + 1, White, TRUE);
	DrawRotaGraph2(CX, CY, 0, 15, 1.0, Rad, Game->Resource.GetBulletGraphicHandle(GraphicHandle + (Wide / 2)), TRUE);
//	DrawModiGraph((SX - DX), (SY + DY), (SX + DX) + 1, (SY - DY), (EX + DX) + 1, (EY - DY) + 1, (EX - DX), (EY + DY) + 1, filter, TRUE);
//	DrawLine((int)EX, (int)EY, (int)SX, (int)SY, Black);
}


