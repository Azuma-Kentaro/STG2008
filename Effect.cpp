#include"Effect.h"
#include"Item.h"
#include"Game.h"
#include"DxLib.h"
#include"Bullet.h"
extern CGame* Game;
int Exp[16];


//=================================================//
CEffect::CEffect(double x, double y)
: CMover(&Game->EffectList, x, y, 0.0, 0.0, 0.0, 0.0)
{}

void CEffect::Draw()
{}

//=================================================//
CExplotion::CExplotion(double x, double y)
: CEffect(x, y)
{
	Time = -1;
	for(int i = 0; i < 16; i++) Exp[i] = 0;
	LoadDivGraph("img\\explotion.png", 16, 8, 2, 64, 64, Exp);
	//Œø‰Ê‰¹‚ÌÄ¶
}

void CExplotion::Update(){
	Time++;
	if(Time == 32) TaskManager->remove(this);
}

void CExplotion::Draw(){
	DrawGraph(X, Y, GraphicHandle, TRUE);
}
//=================================================//
CBossEndEffect::CBossEndEffect(double x, double y)
: CEffect(x, y)
{}

void CBossEndEffect::Update(){
	CTaskManager::iterator i = Game->BulletList.begin();
	CTaskManager::iterator end = Game->BulletList.end();
	for(; i!=end; ++i){
		CBullet* bullet = dynamic_cast<CBullet*>(*i);
		Game->ItemList.add(new CScoreItem(bullet->X, bullet->Y, true));
	}
	Game->BulletList.clear();
	TaskManager->remove(this);
}