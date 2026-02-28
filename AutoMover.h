#ifndef ___Class_AutoMover
#define ___Class_AutoMover

#include "Mover.h"

// 未使用、できればenemyなどはこれから継承できるようにしたい
class CAutoMover : CMover
{
	// グラフィックハンドル
	int graphHndle;
	
	// アルファブレンド
	double alpha;
	
	// 速度、加速度
	double vx, vy, ax, ay;
	
	virtual void ~CAutoMover();
}

#endif