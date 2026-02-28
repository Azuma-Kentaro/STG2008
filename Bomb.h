#ifndef ___Class_Bomb
#define ___Class_Bomb

#include"Mover.h"

//ボムのクラス
class CBomb : public CMover{
protected:
	int KillTime;

	int Alpha;	//アルファブレンド

public:

	CBomb(int KillTime);
	virtual ~CBomb();
	virtual void Update();
};

//ノーマルのボム
class CNormalBomb : public CBomb{
public:
	CNormalBomb();
	virtual void Update();
	virtual void Draw();
};

#endif