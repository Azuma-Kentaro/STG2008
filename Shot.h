#ifndef ___Class_Shot
#define ___Class_Shot

#include"Mover.h"
#include"Option.h"
#include"Enemy.h"

//ショットのクラス
class CShot : public CMover{
protected:
	double AT, Rad;
public:
	CShot(double x, double y, double dir);
	virtual bool Out();
	virtual void Update();
	virtual void Draw();
};

class CMainShot : public CShot{
public:
	CMainShot(double x, double y);
};

class CSubShot : public CShot{
public:
	CSubShot(double x, double y, double dir);
};

class CHomingShot : public CShot{
	CEnemy* Enemy;
public:
	CHomingShot(double x, double y);
	virtual void Update();
	virtual void Draw();
};

class CBeam : public CMover{
protected:
	double AT;
public:
	COption* Option;
	CBeam(COption* option);
	virtual void Update();
	virtual void Draw();
};

#endif

