#ifndef ___Class_Boss
#define ___Class_Boss

#include"Enemy.h"

//汎用ボス　各クラスはここから派生
class CBoss : public CEnemy{
protected:
	int MaxTime;
	double MaxVit;
public:
	CBoss(double x, double y, double vit, int maxtime);
	virtual void Draw();
};

//会話中に突っ立ってるだけの奴
class CBossDisplay : public CBoss{
public:
	bool Start;
	int GetTime() {return Time;}
	CBossDisplay(double x, double y, int maxtime);
	virtual void Draw();
};

//移動するボス
class CStageBossMove : public CBoss{
protected:
	double TX;	//移動先の座標
	double TY;
	int NextNum;	//次に生成する番号
public:
	CStageBossMove(double x, double y, double tx, double ty, int num);
	virtual void Draw();
};

//=============================================================//
//ステージ１ボス（会話中）
class CStage1BossDisplay : public CBossDisplay{
public:
	CStage1BossDisplay(double x, double y);
	virtual void Update();
};

//ステージ１ボス（移動用）
class CStage1Boss : public CStageBossMove{
public:
	CStage1Boss(double x, double y, double tx, double ty, int num);
	virtual void Update();
};

//ステージ１のボス（1段階）
class CStage1Boss1 : public CBoss{
public:
	CStage1Boss1(double x, double y);
	virtual void Update();
};

//ステージ１のボス（2段階）
class CStage1Boss2 : public CBoss{
public:
	CStage1Boss2(double x, double y);
	virtual void Update();
};

//ステージ１のボス（3段階）
class CStage1Boss3 : public CBoss{
public:
	CStage1Boss3(double x, double y);
	virtual void Update();
};
//=============================================================//
//=============================================================//
//ステージ2ボス（会話用)
class CStage2BossDisplay : public CBossDisplay{
public:
	CStage2BossDisplay(double x, double y);
	virtual void Update();
};

//ステージ2ボス（移動用）
class CStage2Boss : public CStageBossMove{
public:
	CStage2Boss(double x, double y, double tx, double ty, int num);
	virtual void Update();
};

//ステージ２のボス（1段階）
class CStage2Boss1 : public CBoss{
public:
	CStage2Boss1(double x, double y);
	virtual void Update();
};

//ステージ２のボス（2段階）
class CStage2Boss2 : public CBoss{
public:
	CStage2Boss2(double x, double y);
	virtual void Update();
};

//ステージ２のボス（3段階）
class CStage2Boss3 : public CBoss{
public:
	CStage2Boss3(double x, double y);
	virtual void Update();
};

//ステージ２のボス（4段階）
class CStage2Boss4 : public CBoss{
public:
	CStage2Boss4(double x, double y);
	virtual void Update();

};

//=============================================================//
//=============================================================//
//ステージ3ボス（会話用)
class CStage3BossDisplay : public CBossDisplay{
public:
	CStage3BossDisplay(double x, double y);
	virtual void Update();
};

//ステージ3ボス（移動用）
class CStage3Boss : public CStageBossMove{
public:
	CStage3Boss(double x, double y, double tx, double ty, int num);
	virtual void Update();
};

//ステージ3のボス（1段階）
class CStage3Boss1 : public CBoss{
public:
	CStage3Boss1(double x, double y);
	virtual void Update();
};

//ステージ3のボス（2段階）
class CStage3Boss2 : public CBoss{
public:
	CStage3Boss2(double x, double y);
	virtual void Update();
};

//ステージ3のボス（3段階）
class CStage3Boss3 : public CBoss{
public:
	CStage3Boss3(double x, double y);
	virtual void Update();
};

//ステージ3のボス（4段階）
class CStage3Boss4 : public CBoss{
public:
	CStage3Boss4(double x, double y);
	virtual void Update();
};

#endif
