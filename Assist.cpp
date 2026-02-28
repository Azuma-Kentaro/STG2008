#include"Assist.h"
#include"Const.h"
#include"Game.h"
#include"Bullet.h"
extern CGame* Game;

//==========================================================//
void Make_N_Way(int n, double x, double y, double theta, double speed, double accel, int bulletnum, int graphichandle);
void Make_N_Circle(int n, double x, double y, double speed, double accel, int bulletnum, int graphichandle);
void Spread(int n, double x, double y, double dir, double speed, int theta, double bias, int bulletnum, int graphichandle);
void Pon_de_Ring(double x, double y, double r, double dir, double speed, double accel, int bulletnum, int graphichandle);

//==========================================================//
CAssist::CAssist(double x, double y)
: CEnemy(x, y, 0.0, 0, 0)
{}

//==========================================================//
CAssist1::CAssist1(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy)
: CAssist(x, y), CX(x), CY(y), ToDir(todir), BaseDir(dir), MaxTime(maxtime), Boss(enemy)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(3);
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	X = CX + 40 * c;
	Y = CY + 40 * s;
}

void CAssist1::Update(){
	if(Boss->Vit > 0){
		double c = cos(Rad);
		double s = sin(Rad);

		X = CX + 40 * c;
		Y = CY + 40 * s;

		if(Time % 50 == 25)
			Make_N_Circle(11, X, Y, 1.5, 0.0, 1, 4);

		//角度の更新
		if(Time < MaxTime){
		Dir = BaseDir + ((1 * ToDir * Time) / MaxTime);
		Rad = BaseRad + ((1 * ToRad * Time) / MaxTime);
		}
		else
			TaskManager->remove(this);
		
		Time++;
	}
	else
		TaskManager->remove(this);
}

//==========================================================//
CAssist2::CAssist2(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy)
: CAssist(x, y), CX(x), CY(y), ToDir(todir), BaseDir(dir), MaxTime(maxtime), Boss(enemy)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(3);
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	X = CX + 40 * c;
	Y = CY + 40 * s;
}

void CAssist2::Update(){
	if(Boss->Vit > 0){
		double c = cos(Rad);
		double s = sin(Rad);

		X = CX + 40 * c;
		Y = CY + 40 * s;

		if(Time % 50 == 25){
			Make_N_Way(1, X, Y, 0.0, 2.0, 0.0, 1, 4);
			Make_N_Way(1, X, Y, 0.0, 2.5, 0.0, 1, 4);
		}

		//角度の更新
		if(Time < MaxTime){
		Dir = BaseDir + ((1 * ToDir * Time) / MaxTime);
		Rad = BaseRad + ((1 * ToRad * Time) / MaxTime);
		}
		else
			TaskManager->remove(this);
		Time++;
	}
	else
		TaskManager->remove(this);
}

//==========================================================//
CAssist3::CAssist3(double x, double y, double dir, double speed, int maxtime, CEnemy* enemy)
: CAssist(x, y), MaxTime(maxtime), Boss(enemy)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(4);
	double rad = (dir * PI / 180.0);
	VX = speed * cos(rad);
	VY = speed * sin(rad);
}

void CAssist3::Update(){
	if(Time < MaxTime){
		X += VX;
		Y += VY;
	}
	else{
		if(VX){
			for(int i = 0; i < 5; i++)
				Game->BulletList.add(new CFreqBullet(20.0 + i * 92.5, Y, 0.0, 3.0, 300, 1, 4));
		}
		if(VY){
			for(int i = 0; i < 5; i++)
				Game->BulletList.add(new CFreqBullet(X, 20.0 + i * 107.5, 3.0, 0.0, 300, 1, 5));
		}
		TaskManager->remove(this);
		return;
	}
	if(Boss->Vit < 0)
		TaskManager->remove(this);
	Time++;
}
//===============================================================//
CAssist4::CAssist4(double x, double y, CEnemy* boss)
: CAssist(x, y), Boss(boss)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(4);
}

void CAssist4::Update(){
	if(Boss->Vit > 0){
		switch(Time % 60){
			case 0:
				Make_N_Circle(7, X, Y, 2.0, 0.0, 1, 4);
				Make_N_Circle(7, X, Y, 2.1, 0.0, 1, 4);
				break;
			case 14:
				Make_N_Circle(8, X, Y, 2.0, 0.0, 1, 5);
				Make_N_Circle(8, X, Y, 2.1, 0.0, 1, 5);
				break;
		}
	}
	else
		TaskManager->remove(this);
	Time++;
}
//===============================================================//
CAssist5::CAssist5(double x, double y, CEnemy* boss)
: CAssist(x, y), Boss(boss)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(5);
}

void CAssist5::Update(){
	if(Boss->Vit > 0){
		if(Time % 30 == 0)
			Spread(10, X, Y, 90.0, -1.0, 60, -0.3, 0, 1);
	}
	else
		TaskManager->remove(this);
	Time++;
}
//===============================================================//
CAssist6::CAssist6(double x, double y, CEnemy* boss)
: CAssist(x, y), Boss(boss)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(6);
}

void CAssist6::Update(){
	if(Boss->Vit > 0){
		if(Time % 30 == 0)
			Spread(10, X, Y, 90.0, -1.0, 60, -0.3, 0, 1);
	}
	else
		TaskManager->remove(this);
	Time++;
}
//===============================================================//
CAssist7::CAssist7(double x, double y, int maxtime, double todir, double dir, CEnemy *enemy)
: CAssist(x, y), CX(x), CY(y), ToDir(todir), BaseDir(dir), MaxTime(maxtime), Boss(enemy)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(4);
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	X = CX + 15 * c;
	Y = CY + 15 * s;
}

void CAssist7::Update(){
	if(Boss->Vit > 0){
		if(Time % 3 == 0){
			Pon_de_Ring(X, Y, 15.0, Dir, 3.7, 0.0, 1, 4);
		}

		double c = cos(Rad);
		double s = sin(Rad);

		X = CX + 15 * c;
		Y = CY + 15 * s;

		//角度の更新
		if(Time < MaxTime){
		Dir = BaseDir + ((1 * ToDir * Time) / MaxTime);
		Rad = BaseRad + ((1 * ToRad * Time) / MaxTime);
		}
		else
			TaskManager->remove(this);
		Time++;
	}
	else
		TaskManager->remove(this);
}

//============================================================//
CAssist8::CAssist8(double x, double y, int maxtime, double todir, double dir, CEnemy *enemy)
: CAssist(x, y), CX(x), CY(y), ToDir(todir), BaseDir(dir), MaxTime(maxtime), Boss(enemy)
{
	GraphicHandle = Game->Resource.GetEnemyGraphicHandle(4);
	BaseRad = (double)(dir / 180.0 * PI);
	ToRad = (double)(todir / 180.0 * PI);
	Rad = BaseRad;	//0秒地点にのみ許される代入
	double c = cos(Rad);
	double s = sin(Rad);

	X = CX + 15 * c;
	Y = CY + 15 * s;
}

void CAssist8::Update(){
	if(Boss->Vit > 0){
		if(Time % 3 == 0){
			Pon_de_Ring(X, Y, 15.0, Dir, 4.0, 0.0, 1, 5);
		}

		double c = cos(Rad);
		double s = sin(Rad);

		X = CX + 15 * c;
		Y = CY + 15 * s;

		//角度の更新
		if(Time < MaxTime){
		Dir = BaseDir + ((1 * ToDir * Time) / MaxTime);
		Rad = BaseRad + ((1 * ToRad * Time) / MaxTime);
		}
		else
			TaskManager->remove(this);
		Time++;
	}
	else
		TaskManager->remove(this);
}

//=============================================================//
CAssist9::CAssist9(double x, double y, double vx, double vy)
: CAssist(x, y)
{
	SetVX(vx);
	SetVY(vy);
}

void CAssist9::Update(){
	X += VX;
	Y += VY;

	if(Time % 5 == 0)
		Spread(5, X, Y, 90.0, 1.0, 30, 0.5, 0, 2);

	Time++;
}












