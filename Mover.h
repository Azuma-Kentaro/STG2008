#ifndef ___Class_Mover
#define ___Class_Mover

#include"Task.h"
#include"DxLib.h"
/*************************************************************************
/* 移動物体のクラス。CTaskクラスより派生する
/* 自機、弾、アイテム、敵などの基底クラス
/* 純粋仮想クラス
/*************************************************************************/
class CMover : public CTask{
public:
	//座標
	double X, Y;
	//当たり判定の端の指定座標
	double T, B, L, R;
	//速度
	double VX, VY, AX, AY;
	//グラフィックハンドル
	int GraphicHandle;
	//タイマー
	int Time;

	//コンストラクタ（当たり判定あり）
	CMover(CTaskManager* task_manager, double x, double y,
			double t, double b, double l, double r)
		:CTask(task_manager), X(x), Y(y),
			T(t), B(b), L(l), R(r), Time(0)
	{}

	//コンストラクタ(当たり判定なし)
	CMover(CTaskManager* task_manager, double x, double y)
		:CTask(task_manager), X(x), Y(y), 
		 T(0), B(0), L(0), R(0), Time(0)
	{}

	virtual bool Out();

	//当たり判定処理（他の移動物体を指定）
	bool Hit(CMover* m){
		return 
			X + L < m->X + m->R && X + R > m->X + m->L &&
			Y + T < m->Y + m->B && Y + B > m->Y + m->T;
	}

	//当たり判定処理(当たり判定を指定)
	bool Hit(CMover* m, double t, double b, double l, double r){
		return 
			X + l < m-> X + m->R && X + r > m->X + m->L &&
			Y + t < m-> Y + m->B && Y + b > m->Y + m->T;
	}

	void SetVX(double vx)	{ VX = vx;	}
	void SetVY(double vy)	{ VY = vy;	}
	void SetAX(double ax)	{ AX = ax;	}
	void SetAY(double ay)	{ AY = ay;	}
	void SetArea(double t, double b, double l, double r){
		T = t; B = b; L = l; R = r;
	}

};

#endif