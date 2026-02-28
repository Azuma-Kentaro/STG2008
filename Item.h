#ifndef ___Class_Item
#define ___Class_Item

#include"Mover.h"

class CItem : public CMover{
protected:
	bool AutoMode;	//自動回収されるかどうか
public:
	//コンストラクタ
	CItem(double x, double y);
	//自動回収モード設定
	void SetAutoMode(bool mode)	{	AutoMode = mode;	}
	virtual void Update();
	virtual void Draw();
};

class CSPowerItem : public CItem{
public:
	CSPowerItem(double x, double y);
	virtual void Update();
	
};

class CBPowerItem : public CItem{
public:
	CBPowerItem(double x, double y);
	virtual void Update();
	
};

class CScoreItem : public CItem{
public:
	CScoreItem(double x, double y);
	CScoreItem(double x, double y, bool automode);
	virtual void Update();
	
};

#endif