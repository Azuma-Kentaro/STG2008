#ifndef ___Class_Enemy
#define ___Class_Enemy

#include"Mover.h"
#include"MyShip.h"

class CEnemy : public CMover{
public:
	double Vit;
	int Score;
	CEnemy(double x, double y,	double vit, int score, int num);
	virtual void Draw();
	virtual bool Out();
	void InterSect();
};

class CSmallEnemy : public CEnemy {
public:
	CSmallEnemy(double x, double y,	double vit, int score, int num);
	virtual void Update();
};

class CEnemyL1 : public CSmallEnemy{
public:
	CEnemyL1(double x, double y);
	virtual void Update();
};

class CEnemyL2 : public CSmallEnemy{
public:
	CEnemyL2(double x, double y);
	virtual void Update();
};

class CEnemyL3 : public CSmallEnemy{
public:
	CEnemyL3(double x, double y);
	virtual void Update();
};

class CEnemyL4 : public CSmallEnemy{
public:
	CEnemyL4(double x, double y);
	virtual void Update();
};

class CEnemyL5 : public CSmallEnemy{
public:
	CEnemyL5(double x, double y);
	virtual void Update();
};

class CEnemyL6 : public CSmallEnemy{
public:
	CEnemyL6(double x, double y);
	virtual void Update();
};

class CEnemyL7 : public CSmallEnemy{
public:
	CEnemyL7(double x, double y);
	virtual void Update();
};

class CEnemyL8 : public CSmallEnemy{
public:
	CEnemyL8(double x, double y);
	virtual void Update();
};

class CEnemyL9 : public CSmallEnemy{
protected:
	int Wait;
	int Stop;
public:
	CEnemyL9(double x, double y, int wait);
	virtual void Update();
	static CEnemy* NEW(double x, double y);
};

//‚Q–Ê
class CEnemyL10 : public CSmallEnemy{
public:
	CEnemyL10(double x, double y);
	virtual void Update();
};

class CEnemyL11 : public CSmallEnemy{
public:
	CEnemyL11(double x, double y);
	virtual void Update();
};

class CEnemyL12 : public CSmallEnemy{
public:
	CEnemyL12(double x, double y);
	virtual void Update();
};

class CEnemyL13 : public CSmallEnemy{
public:
	CEnemyL13(double x, double y);
	virtual void Update();
};

class CEnemyL14 : public CSmallEnemy{
public:
	CEnemyL14(double x, double y);
	virtual void Update();
};

class CEnemyL15 : public CSmallEnemy{
public:
	CEnemyL15(double x, double y);
	virtual void Update();
};







#endif