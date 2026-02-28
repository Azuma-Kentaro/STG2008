#ifndef ___Class_Effect
#define	___Class_Effect

#include "Mover.h"

class CEffect : public CMover{
public:
	CEffect(double x, double y);
	virtual void Draw();
};

//爆発を演出するクラス
class CExplotion : public CEffect{
public:
	CExplotion(double x, double y);
	virtual void Update();
	virtual void Draw();
};

//ショットが命中したときのエフェクト
class CShotEffect : public CEffect{

};


//敵の弾が当たったときのエフェクト
class CBulletEffect : public CEffect{


};

//ボスを倒した時のエフェクト
class CBossEndEffect : public CEffect{
public:
	CBossEndEffect(double x, double y);
	virtual void Update();
};



#endif