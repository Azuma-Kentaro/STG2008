#include"DxLib.h"
#include"STG.h"
extern int BackGround;

CGame::CGame() : BombActive(false), Pause(false), ExitFlag(false),MyShip(0)
{
	KeyManager.Init();
}

void CGame::Update(){
	KeyManager.Update();
	input.Update();

	if(!Pause){
		if(MyShip)MyShip->Update();
		OptionList.Update();
		ShotList.Update();
		BeamList.Update();
		BombList.Update();
		EnemyList.Update();
		BulletList.Update();
		ItemList.Update();
		LaserList.Update();
		EffectList.Update();
	
//		Resource.Update();
	}

	SceneList.Update();
}

void CGame::Draw(){
	ClearDrawScreen();	//‰æ–Ê‚ðƒNƒŠƒA

	DrawGraph(0, 0 , BackGround, TRUE);
	ShotList.Draw();
	BeamList.Draw();
	EnemyList.Draw();
	EffectList.Draw();
	OptionList.Draw();
	ItemList.Draw();
	if(MyShip)MyShip->Draw();
	BulletList.Draw();
	BombList.Draw();
	LaserList.Draw();
	//Resource.Draw();
	SceneList.Draw();
	
	ScreenFlip();	//— ‰æ–Ê‚ð•\‰æ–Ê‚Ö
}

void CGame::Run(){
	while(!ExitFlag){		
		Update();
		Draw();
		if(ProcessMessage() == -1) break;
	}
}
void CGame::MakePlayer(){
	CMyShip *p;
	switch(this->State.PlayerType + 1){
		case 1:
			p = new CAppearingMyShipType1();
			break;
		case 2:
			p = new CAppearingMyShipType2();
			break;
		case 3:
			p = new CAppearingMyShipType3();
			break;
	}
	SetMyShip(p);
}

void CGame::InitList(){
//	Resource.InitList();
	MyShip = 0;
	ShotList.clear();
	BeamList.clear();
	BulletList.clear();
	EnemyList.clear();
	ItemList.clear();
	BombList.clear();
	LaserList.clear();
	OptionList.clear();
	EffectList.clear();
}
