#ifndef ___Class_Bullet
#define ___Class_Bullet

#include"Mover.h"

//弾クラスのスーパークラス
class CBullet : public CMover{
protected:
	//速度、加速度、弾が向かう角度、グラフィックハンドル
	double Dir, Rad;
public:

	//コンストラクタ
	CBullet(double x, double y, double dir, int bulletnum, int graphichandle);
	virtual void Update();
	virtual void Draw();
	virtual bool Out();
};

//方向弾のクラス
class CDirBullet : public CBullet{
public:
	CDirBullet(double x, double y, double dir, double speed, double accel, int bulletnum, int graphichandle);
	CDirBullet(double x, double y, double dir, double speed, double ax, double ay, int bulletnum, int graphichandle);
	virtual void Update();
};

//狙い撃ち弾のクラス
class CAimBullet : public CBullet{
public:
	CAimBullet(double fx, double fy, double tx, double ty, double dir, double spd, double accel, int bulletnum, int graphichandle);
	virtual void Update();
};

//分裂弾のクラス
class CSplitBullet : public CBullet{
public:
	CSplitBullet(double x, double y, double dir, double speed, double accel, int bulletnum, int graphichandle, int time);
	virtual void Update();
};

//旋回弾
class CTurnBullet : public CBullet{
	double Speed;
	double TX, TY;
public:
	CTurnBullet(double x, double y, double tx, double ty, double dir, double speed, double accel, double speed2,int time, int bulletnum, int graphichandle);
	virtual void Update();
};

//単振動する弾
//ただ単に２ボスで使いたいだけ
class CFreqBullet : public CBullet{
protected:
	int MaxTime;
	double CX, CY;
public:
	CFreqBullet(double x, double y, double vx, double vy, int maxtime, int bulletnum, int graphichandle);
	virtual void Update();
};

//反射弾
//3ボスで使用
class CRefBullet : public CBullet{
	int MaxTime;
public:
	CRefBullet(double x, double y, double speed, double dir, int bulletnum, int graphichandle);
	virtual void Update();
};



#endif