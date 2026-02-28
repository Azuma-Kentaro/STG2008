#ifndef ___Class_Laser
#define ___CLass_Laser

#include"Mover.h"

class CLaser : public CMover{
protected:
	//SX:先端	EX:末尾 
	double SX, SY, EX, EY, Rad, Dir, DX, DY, Wide, Length;
	void InterSect();
public:
	CLaser(double x, double y, double dir, double speed, double wide, double length);
	virtual void Draw();
};

//ショートレーザー
class CSLaser : public CLaser{
public:
	CSLaser(double x, double y, double speed, double dir, int graphichandle);
	virtual void Update();
};

//回転レーザー（加速あり）
class CRotaLaser1 : public CLaser{
protected:
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CRotaLaser1(double x, double y, double todir, double dir, int maxtime, int graphichandle);
	virtual void Update();
	virtual void Draw();
};

//回転レーザー（加速なし）
class CRotaLaser2 : public CLaser{
protected:
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CRotaLaser2(double x, double y, double todir, double dir, int maxtime, int graphichandle);
	virtual void Update();
	virtual void Draw();
};


#endif