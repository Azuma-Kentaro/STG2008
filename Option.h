#ifndef ___Class_Option
#define ___Class_Option

#include"Mover.h"

class COption : public CMover{
protected:
	double _dx, _dy; // 自機からのズレ
public:
	COption(double dx, double dy);
	static int OldPower;		//１フレーム前のパワー
	virtual void Draw();
	virtual void Update();
	virtual void Shot() = 0;	//オプションが発射するサブショットを決定
};

//====================================================//
class COptionA : public COption{
public:
	COptionA(double x, double y);
	virtual void Shot();
	static void MakeOption();
	
};

//==============================================//

class COptionB : public COption{
public:
	COptionB(double x, double y);
	virtual void Shot();
	static void MakeOption();
};

//===============================================//

class COptionC : public COption{
public:
	COptionC(double x, double y);
	virtual void Shot();
	static void MakeOption();
};

//===============================================//
#endif