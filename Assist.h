#if !defined(___Class_Assist)
#define		 ___Class_Assist

#include"Enemy.h"

//弾幕生成補助の基底クラス
class CAssist : public CEnemy{
public:
	CAssist(double x, double y);
};

//２ボスで使用
class CAssist1 : public CAssist{
protected:
	CEnemy* Boss;
	double Rad, Dir;
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CAssist1(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy);
	virtual void Update();
};

//２ボスで使用
class CAssist2 : public CAssist{
protected:
	CEnemy* Boss;
	double Rad, Dir;
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CAssist2(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy);
	virtual void Update();
};

//２ボスで使用
class CAssist3 : public CAssist{
protected:
	CEnemy* Boss;
	int MaxTime;
public:
	CAssist3(double x, double y, double dir, double speed, int maxtime, CEnemy* enemy);
	virtual void Update();
};

//２ボスで使用
class CAssist4 : public CAssist{
protected:
	CEnemy* Boss;
public:
	CAssist4(double x, double y, CEnemy* boss);
	virtual void Update();
};

//２ボスで使用
class CAssist5 : public CAssist{
protected:
	CEnemy* Boss;
public:
	CAssist5(double x, double y, CEnemy* boss);
	virtual void Update();
};

//２ボスで使用
class CAssist6 : public CAssist{
protected:
	CEnemy* Boss;
public:
	CAssist6(double x, double y, CEnemy* boss);
	virtual void Update();
};

//3ボスで使用(反時計回りポンデリング)
class CAssist7 : public CAssist{
protected:
	CEnemy* Boss;
	double Rad, Dir;
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CAssist7(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy);
	virtual void Update();
};

//3ボスで使用（時計回りポンデリング）
class CAssist8 : public CAssist{
protected:
	CEnemy* Boss;
	double Rad, Dir;
	//回転中心
	double CX, CY, ToDir, ToRad, BaseDir, BaseRad;
	int MaxTime;
public:
	CAssist8(double x, double y, int maxtime, double todir, double dir, CEnemy* enemy);
	virtual void Update();
};

//3ボスで使用
class CAssist9 : public CAssist{
public:
	CAssist9(double x, double y, double vx, double vy);
	virtual void Update();
};

#endif