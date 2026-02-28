#include"Bomb.h"
#include"DxLib.h"
#include"Game.h"

extern CGame* Game;

//=====================================================//

CBomb::CBomb(int killtime)
:CMover(&Game->BombList, 0, 0), KillTime(killtime)
{
	Game->BombActive = true;
}

CBomb::~CBomb(){
	Game->BombActive = false;
}

void CBomb::Update(){
	Time++;
	if(!(Time < KillTime)) TaskManager->remove(this);
}

//====================================================//
CNormalBomb::CNormalBomb()
: CBomb(30)
{

}

void CNormalBomb::Update(){
	Game->BulletList.clear();
	CBomb::Update();
}

void CNormalBomb::Draw(){
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	DrawCircle(205, 235, 8 * Time, FALSE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
