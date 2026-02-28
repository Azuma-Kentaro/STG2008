#ifndef ___Class_MyShip
#define	___Class_MyShip

#include"Mover.h"

//======================================================//
//自機のクラス CMoverクラスより派生
class CMyShip : public CMover{
protected:
	int ShotTime;
	double Vit;
	virtual void Shot();	//発射するショットを決定
public:
	CMyShip(double x, double y);
	virtual void Update();
	virtual void Draw();
	void ShotStop() { ShotTime = -1; }
	void ShotStart(){ ShotTime = 0; }
	void DecVit()	{ Vit--;		}
};

//通常時の自機を表すクラス
//CMyShipより派生
class CNormalMyShip : public CMyShip{
public:
	CNormalMyShip(double x, double y);
};

//ピチューン時の自機を表すクラス
//喰らいボムのみ実行可能
class CMyShipCrash : public CMyShip{
public:
	CMyShipCrash(double x, double y);
	virtual ~CMyShipCrash();
};

//復活時の自機を表すクラス(点滅で当たり判定なし)
//CMyShipより派生
class CRevivalMyShip : public CMyShip{
public:
	CRevivalMyShip(double x, double y);
	virtual void Draw();
};

//出現時の自機(画面下から登場。操作不可）
class CAppearingMyShip : public CMyShip{
public:
	CAppearingMyShip();
};

//=====================================================//
//通常の自機
class CNormalMyShipType1 : public CNormalMyShip{
public:
	CNormalMyShipType1(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//被弾したときの自機
class CMyShipType1Crash : public CMyShipCrash{
public:
	CMyShipType1Crash(double x, double y);
	virtual void Update();
};

//無敵状態の自機
class CRevivalMyShipType1 : public CRevivalMyShip{
public:
	CRevivalMyShipType1(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//画面下から沸いてくる自機（操作不可）
class CAppearingMyShipType1 : public CAppearingMyShip{
public:
	CAppearingMyShipType1();
	virtual void Update();
};

//=====================================================//
//通常の自機
class CNormalMyShipType2 : public CNormalMyShip{
public:
	CNormalMyShipType2(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//被弾したときの自機
class CMyShipType2Crash : public CMyShipCrash{
public:
	CMyShipType2Crash(double x, double y);
	virtual void Update();
};

//無敵状態の自機
class CRevivalMyShipType2 : public CRevivalMyShip{
public:
	CRevivalMyShipType2(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//画面下から沸いてくる自機（操作不可）
class CAppearingMyShipType2 : public CAppearingMyShip{
public:
	CAppearingMyShipType2();
	virtual void Update();
};

//========================================================//
class CNormalMyShipType3 : public CNormalMyShip{
public:
	CNormalMyShipType3(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//被弾したときの自機
class CMyShipType3Crash : public CMyShipCrash{
public:
	CMyShipType3Crash(double x, double y);
	virtual void Update();
};

//無敵状態の自機
class CRevivalMyShipType3 : public CRevivalMyShip{
public:
	CRevivalMyShipType3(double x, double y);
	virtual void Shot();
	virtual void Update();
};

//画面下から沸いてくる自機（操作不可）
class CAppearingMyShipType3 : public CAppearingMyShip{
public:
	CAppearingMyShipType3();
	virtual void Update();
};

#endif