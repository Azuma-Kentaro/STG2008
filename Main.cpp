#include "DxLib.h"
#include "STG.h"
#include "Const.h"

CGame* Game;

int White;
int Gray;
int Black;

int Frame;
int BackGround;
int Option;
int SubShot;
int Shot;
int Bullet[10][4];	//‚à‚Á‚Æ•K—v‚È‚ç”Žš‚ð•ÏX
int ship;
int Enemy[10];
int Item[10];
int BossGraph;

int titlebgm;

int WINAPI WinMain(HINSTANCE hInstance,  HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
	ChangeWindowMode( TRUE );
	if(SetGraphMode(WIND_X, WIND_Y, COLOR_DEPTH) != DX_CHANGESCREEN_OK){ return -1;}
	if(DxLib_Init() == -1 && SetDrawScreen( DX_SCREEN_BACK )!=0){
		return -1;
	}

	
	White = GetColor(255, 255, 255);
	Gray = GetColor(180, 180, 180);
	Black = GetColor(0, 0, 0);

	Game = new CGame();

	Game->SceneList.add(new CPrepareTitle());	

	Game->Run();
	
	DxLib_End();
	return 0;
}