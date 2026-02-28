#include"STG.h"
#include "Manager.h"
#include"ResourceStore.h"
#include "Const.h"
#include <boost/ref.hpp>
#include <boost/thread.hpp>
#include <boost/filesystem/path.hpp>
#include <boost/filesystem/operations.hpp>
#include <boost/filesystem/fstream.hpp>

using namespace std;
namespace fs = boost::filesystem;
extern int White;
extern int Gray;
extern CGame* Game;
extern int Frame;
extern int BackGround;
extern int titlebgm;
extern int BossGraph;

int hukidasi;	//吹き出し画像
int filter;	//Game Over用の画像
string CReadReplay::Selected = ReplayFile[0];

//タイトル用
enum{	MENU_START, MENU_REPLAY, MENU_EXIT, NUM_MENU_ITEMS };
//機体選択用
enum{	TYPE1, TYPE2, TYPE3, NUM_PMENU_ITEMS };
//ポーズ用
enum{	STAGE_COUNTINU, STAGE_EXIT, NUM_SMENU_ITEMS };
//ゲームオーバー用
enum{	BACK_TITLE, SAVE_REPLAY, NUM_EMENU_ITEMS }; 
//=======================================================//
//コンストラクタ
CScene::CScene()
: CTask(&Game->SceneList), Count(0), PrevInput(true), Menu(0)
{}

//=======================================================//
CLoadTitle::CLoadTitle(CPrepareTitle* p)
: P(p)
{}

void CLoadTitle::operator()(){
	CResourceStore resource;
	
	resource.SetSoundHandle(LoadSoundMem("sound\\title.wav"));	//0:タイトルBGM
	titlebgm = LoadSoundMem("sound\\title.wav");
	filter = LoadGraph("img\\gameover.png");
	WaitTimer(3000);

	Game->Resource = resource;
	P->Loading = true;
}

//=========================================================//
CPrepareTitle::CPrepareTitle()
: CScene(), Loading(false),load(this)
{
	BackGround = LoadGraph("img\\loadtitle.png"); 
	boost::thread thrd(boost::ref(load));
}

void CPrepareTitle::Update(){
	Count += 5;

	if(Loading){
		TaskManager->add(new CTitle());
		TaskManager->remove(this);
	}
	Count = Count % 255;
}

void CPrepareTitle::Draw(){
	SetDrawBright(Count, Count, Count);
	DrawString(400, 460, "Now Loading", White);
	SetDrawBright(255, 255, 255);
}

//=======================================================//
CTitle::CTitle()
: CScene()
{
	Count = -30;
	BackGround = LoadGraph("img\\title.png");
}

void CTitle::Update(){
	if(CheckSoundMem(titlebgm) == 0)
		PlaySoundMem(titlebgm , DX_PLAYTYPE_BACK);//バックグラウンド再生

	if(Count) Count++;
	else{
			if(Game->KeyManager.getInput().IsEnter() == 1)
				Count++;
	}	
	if(Count > 60){
		TaskManager->add(new CTitleMenu());
		TaskManager->remove(this);
	}
	PrevInput = Game->KeyManager.getInput().IsEnter();
}

void CTitle::Draw(){
	DrawString(160, 400, "Please Press Enter", White);
}

//=======================================================//
CTitleMenu::CTitleMenu()
: CScene()
{
	Menu = MENU_START;
	BackGround = LoadGraph("img\\title.png");
}

//移動
//メニューの項目の選択や実行を行う
void CTitleMenu::Update(){
	KeyState keystate = Game->KeyManager.getInput();

	//前回の入力がなかったときのみ操作を受け付ける
	if(!PrevInput){
		if(keystate.IsUp() && Menu > 0) Menu--;
		if(keystate.IsDown() && Menu < NUM_MENU_ITEMS - 1)Menu++;

		//実行
		if(keystate.IsEnter()){
			switch(Menu){

				//ゲーム開始
				case MENU_START:
					TaskManager->add(new CPlayerSelect());
					TaskManager->remove(this);
					return;
					break;
				//リプレイ
				case MENU_REPLAY:
					TaskManager->add(new CReadReplay());
					TaskManager->remove(this);
					break;
				//プログラム終了
				case MENU_EXIT:
					Game->ExitFlag = true;
					break;
			}
		}
	}

	//前の入力情報を保存(↑か↓が入力されていたら次の回で入力不可能)
	PrevInput = (keystate.IsUp() || keystate.IsDown() || keystate.IsEnter());
}

//描画
void CTitleMenu::Draw(){
	DrawString(100, 400, "START", Menu == MENU_START ? White : Gray);
	DrawString(120, 430, "REPLAY", Menu == MENU_REPLAY ? White : Gray);
	DrawString(140, 460, "EXIT", Menu == MENU_EXIT ? White : Gray);
}
//=======================================================//
CReadReplay::CReadReplay()
: CScene()
{
	Menu = -1;
	BackGround = LoadGraph("img\\readreplay.png");
	//Existの初期化(存在するファイルの確認)
	for(int i = 0; i < 22; i++){
		string file = "rep\\" + ReplayFile[i];
		fs::path target(file);
		//ファイルが存在する
		if(Exist[i] = fs::exists(target))
			Menu = 0;
	}
}

void CReadReplay::Update()
{
	KeyState keystate = Game->KeyManager.getInput();
	//前回の入力がなかったときのみ操作を受け付ける
	if(!PrevInput){
		if(keystate.IsUp() && Menu > 0){
			for(int i = Menu; i > 0;){
				if(Exist[--i]){
					Menu = i;
					break;
				}
			}
		}
		else if(keystate.IsDown() && Menu < 21){
			for(int i = Menu; i < 21;)
			{
				if(Exist[++i]){
					Menu = i;
					break;
				}
			}
		}
		else if(keystate.IsEsc()){
			TaskManager->add(new CTitleMenu());
			TaskManager->remove(this);
		}
		//実行
		if(keystate.IsEnter()){
			StopSoundMem(titlebgm);
			Selected = ReplayFile[Menu];
			Game->State.ReplayMode = true;
			TaskManager->add(new CPrepareStage1());
			TaskManager->remove(this);
			return;
		}
	}
	PrevInput = (keystate.IsUp() || keystate.IsDown() || keystate.IsEnter() || keystate.IsEsc());
}

void CReadReplay::Draw()
{
	for(int i = 0; i < 22; i++){
		DrawString(100, 40 + i * 15, Exist[i] ? ReplayFile[i].c_str() : "---------" , i == Menu ? White : Gray);
	}
}
//=======================================================//
CWriteReplay::CWriteReplay()
: CScene(), NowWriting(false)
{
	BackGround = LoadGraph("img\\writereplay.png");
	//Existの初期化(存在するファイルの確認)
	for(int i = 0; i < 22; i++){
		string file = "rep\\" + ReplayFile[i];
		fs::path target(file);
		//ファイルが存在する
		Exist[i] = fs::exists(target);
	}
}

void CWriteReplay::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	if(!PrevInput){
		if(keystate.IsUp() && Menu > 0) Menu--;
		if(keystate.IsDown() && Menu < 22) Menu++;

		if(keystate.IsEnter()){
			if(Menu == 22){
				TaskManager->remove(this);
				TaskManager->add(new CPrepareTitle());
			}
			else{
			Selected = ReplayFile[Menu];
			NowWriting = true;
			return;
			}
		}
	}

	if(NowWriting){
		Game->KeyManager.Save("rep\\" + Selected);
		TaskManager->remove(this);
		TaskManager->add(new CWriteReplay());
	}
	PrevInput = (keystate.IsUp() || keystate.IsDown() || keystate.IsEnter());
}

void CWriteReplay::Draw(){
	for(int i = 0; i < 22; i++){
		DrawString(100, 40 + i * 15, Exist[i] ? ReplayFile[i].c_str() : "---------" , i ==  Menu ? White : Gray);
	}
	DrawString(100, 400, "タイトルへ戻る", Menu == 22 ? White : Gray);
	if(NowWriting)
		DrawString( 300, 200, "Saving ReplayData...", White);
}

//=======================================================//
CPlayerSelect::CPlayerSelect()
: CScene()
{
	BackGround = LoadGraph("img\\playerselect.png");
}

void CPlayerSelect::Update(){
	if(Count > 60){		//60フレーム後次の画面へ
			StopSoundMem(titlebgm);
			TaskManager->add(new CPrepareStage1());
			TaskManager->remove(this);
			return;
	}

	if(Count != 0){ 
		Count++;	//0になるまで入力できないようにする。
		return;
	}
	else{
		KeyState keystate = Game->KeyManager.getInput();
		//前回の入力がなかったときのみ操作を受け付ける
		if(!PrevInput){
			if(keystate.IsUp() && Menu > 0) Menu--;
			if(keystate.IsDown() && Menu < NUM_PMENU_ITEMS - 1)Menu++;
			if(keystate.IsEsc()){
				TaskManager->add(new CTitleMenu());
				TaskManager->remove(this);
				return;
			}
			//実行
			if(keystate.IsEnter()){
				switch(Menu){
					case TYPE1:
						Game->State.InitState(Menu);
						Count++;
						break;
					case TYPE2:
						Game->State.InitState(Menu);
						Count++;
						break;
					case TYPE3:
						Game->State.InitState(Menu);
						Count++;
						break;
				}
			}
		}
	
	//前の入力情報を保存(↑か↓が入力されていたら次の回で入力不可能)
		PrevInput = (keystate.IsDown() || keystate.IsUp() || keystate.IsEnter() || keystate.IsEsc());
	}
}

void CPlayerSelect::Draw(){
	DrawString(200, 200, "TYPE1", Menu == TYPE1 ? White : Gray);
	DrawString(200, 230, "TYPE2", Menu == TYPE2 ? White : Gray);
	DrawString(200, 260, "TYPE3", Menu == TYPE3 ? White : Gray);
}
//=======================================================//
CLoadStage1::CLoadStage1(CPrepareStage1 *p)
: P(p)
{}

void CLoadStage1::operator()(){
		CResourceStore resource;

		//リプレイ再生時（キー配列の準備及び乱数の種のセット
		if(Game->State.ReplayMode){
			Game->KeyManager.Load("rep\\" + CReadReplay::Selected);
		}
		else{
			Game->KeyManager.setSeed(GetNowCount());
		}
		SRand(Game->KeyManager.getSeed());

		//自機関連の画像の読み込み
		resource.SetPlayerGraphicHandle(LoadGraph("img\\myship.png"));
		resource.SetPlayerGraphicHandle(LoadGraph("img\\option.png"));
		resource.SetPlayerGraphicHandle(LoadGraph("img\\pshot.png"));
		resource.SetPlayerGraphicHandle(LoadGraph("img\\subshot.png"));
		//アイテム関連の画像の読み込み
		resource.SetItemGraphicHandle(LoadGraph("img\\spower.png"));
		resource.SetItemGraphicHandle(LoadGraph("img\\bpower.png"));
		resource.SetItemGraphicHandle(LoadGraph("img\\score.png"));
		//敵弾関連の画像の読み込み
		resource.SetBulletGraphicHandle(LoadGraph("img\\sspherer.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\ssphereb.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\sspherey.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\ssphereg.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\mspherer.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\msphereb.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\mspherey.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\msphereg.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bspherer.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bsphereb.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bspherey.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bsphereg.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\ricebullet.png"));
		//敵弾（ボス）の読み込み([13]から)
		resource.SetBulletGraphicHandle(LoadGraph("img\\byu.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\btu.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bku.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bri.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bsi.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bte.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bi.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bne.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\bex.png"));

		resource.SetBulletGraphicHandle(LoadGraph("img\\petitlaserb.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\llaserb5.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\llaserb4.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\llaserb3.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\llaserb2.png"));
		resource.SetBulletGraphicHandle(LoadGraph("img\\llaserb1.png"));
		//敵関連の画像の読み込み
		resource.SetEnemyGraphicHandle(LoadGraph("img\\supu.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\marisa.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\patyu.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\assist1.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\assist3.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\assist5.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\assist6.png"));
		resource.SetEnemyGraphicHandle(LoadGraph("img\\kimee.png"));



		Frame = LoadGraph("img\\frame.png");
		Game->Resource = resource;
		Game->Script = new CScript("stage1.txt");

	WaitTimer(3000);

	P->Loading = true;
}

//=======================================================//
CPrepareStage1::CPrepareStage1()
: CScene(), Loading(false), load(this)
{
	BackGround = LoadGraph("img\\loadstage1.png"); 
	boost::thread thrd(boost::ref(load));
}

void CPrepareStage1::Update(){
	Count += 5;
	if(Loading){
		TaskManager->add(new CStage());
		TaskManager->remove(this);
		Game->MakePlayer();
		if(!Game->State.ReplayMode)Game->KeyManager.Init();
		else Game->KeyManager.TimeInit();
	}
	Count = Count % 255;
}

void CPrepareStage1::Draw(){
	SetDrawBright(Count, Count, Count);
	DrawString(400, 460, "Now Loading", White);
	SetDrawBright(255, 255, 255);
}
//=======================================================//
CConversation::CConversation()
: CScene(), Ptr(0)
{
	hukidasi = LoadGraph("img\\hukidasi.png");
	Game->GetMyShip()->ShotStop();
	Count = 0;
}

CConversation::~CConversation()
{
	Game->GetMyShip()->ShotStart();
}

void CConversation::Draw(){
	DrawRotaGraph(205, 400, 1.0, 0.0, hukidasi,TRUE);
	DrawString(20, 380, StageTalk[Ptr].c_str(), White);
}

//=======================================================//
CConversation1::CConversation1()
: CConversation()
{
	StageTalk[0] = " ";
	StageTalk[1] = "ゆっくりしていってね！！";
	StageTalk[2] =	"ゆっくりしね！！";
	StageTalk[3] = " ";
	Boss = new CStage1BossDisplay(-10.0, 100.0);
	Game->EnemyList.add(Boss);
}

void CConversation1::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	if(Count) Count++;
	else{
		if(!PrevInput){
			if(keystate.IsEnter() && Boss->GetTime() >= 420){
				switch(Ptr){
					case 3:
						Count++;
						break;
					default:
						Count = -60;
						Ptr++;
						break;
				}
			}
		}
	}
	PrevInput = keystate.IsEnter();
	if(Count == 120){
		Boss->Start = true;
		TaskManager->remove(this);
	}
}

//=======================================================//
CConversation2::CConversation2()
: CConversation()
{
	StageTalk[0] = " ";
	StageTalk[1] = "むきゅー、むきゅ、むっきゅー！";
	StageTalk[2] =	"貴方、侵入者ね！";
	StageTalk[3] = " ";
	Boss = new CStage2BossDisplay(205.0, -60.0);
	Game->EnemyList.add(Boss);
}

void CConversation2::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	if(Count) Count++;
	else{
		if(!PrevInput){
			if(keystate.IsEnter() && Boss->GetTime() >= 420){
				switch(Ptr){
					case 3:
						Count++;
						break;
					default:
						Count = -60;
						Ptr++;
						break;
				}
			}
		}
	}
	PrevInput = keystate.IsEnter();
	if(Count == 120){
		Boss->Start = true;
		TaskManager->remove(this);
	}
}
//=======================================================//
CConversation3::CConversation3()
: CConversation()
{
	StageTalk[0] = " ";
	StageTalk[1] = "おお、ここまでここまで";
	StageTalk[2] = "我等のゆっくりを妨げる貴方は";
	StageTalk[3] = "ここで　死　ぬ　が　よ　い ！";
	StageTalk[4] = " ";
	Boss = new CStage3BossDisplay(205.0, 100.0);
	Game->EnemyList.add(Boss);
}

void CConversation3::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	if(Count) Count++;
	else{
		if(!PrevInput){
			if(keystate.IsEnter() && Boss->GetTime() >= 420){
				switch(Ptr){
					case 4:
						Count++;
						break;
					default:
						Count = -60;
						Ptr++;
						break;
				}
			}
		}
	}
	PrevInput = keystate.IsEnter();
	if(Count == 120){
		Boss->Start = true;
		TaskManager->remove(this);
	}
}
//=======================================================//
CStage::CStage()
: CScene()
{
	Game->Script->Init();
}	

void CStage::Update(){
	KeyState keystate = Game->KeyManager.getInput();
	if(!(Game->Pause) && !PrevInput && keystate.IsEsc()){
		TaskManager->add(new CPause());
	}
	if(Game->Pause){
		return;
	}
	if(Game->State.GetPlayerNum() < 0){
		Game->Script->Pause();
		if(Game->State.ReplayMode){
			TaskManager->clear();
			Game->InitList();
			Game->State.ReplayMode = false;
			Game->KeyManager.Init();
			TaskManager->add(new CReadReplay());
		}
		else{
			TaskManager->add(new CGameOver());
		}
	}
	Game->Script->Run();
	PrevInput = keystate.IsEsc();
}

void CStage::Draw(){
	DrawGraph(0, 0, Frame, TRUE);
	Game->State.Draw();
}

//=======================================================//
CPause::CPause()
:CScene()
{
	Game->Pause = true;
	Game->Script->Pause();
}

CPause::~CPause(){
	Game->Pause = false;
	Game->Script->Resume();
}

void CPause::Update(){
	KeyState keystate = Game->KeyManager.getInput();

	//前回の入力がなかったときのみ操作を受け付ける
	if(!PrevInput){
		if(keystate.IsUp() && Menu > 0) Menu--;
		if(keystate.IsDown() == 1 && Menu < NUM_SMENU_ITEMS - 1)Menu++;
	
		//実行
		if(keystate.IsEnter()){
			switch(Menu){
				//続行
				case STAGE_COUNTINU:
					TaskManager->remove(this);
					break;
				//ゲームをやめる
				case STAGE_EXIT:
					TaskManager->clear();
					Game->InitList();
					TaskManager->add(new CPrepareTitle());
					break;
			}
		}
	}
	PrevInput = (keystate.IsUp() || keystate.IsDown() || keystate.IsEnter());
}
void CPause::Draw(){
	DrawString(170, 200, "休憩中", White);
	DrawString(200, 400, "続行する", Menu == STAGE_COUNTINU ? White : Gray);
	DrawString(200, 430, "ゲームを止める", Menu == STAGE_EXIT ? White : Gray);
	Game->State.Draw();
}

//========================================================//
CGameOver::CGameOver()
: CScene()
{
	Game->Pause = true;
}

CGameOver::~CGameOver()
{
	Game->Pause = false;
}

void CGameOver::Update(){
	KeyState keystate = Game->KeyManager.getInput();

	
	//前回の入力がなかったときのみ操作を受け付ける
	if(!PrevInput){
		if(keystate.IsUp() && Menu > 0) Menu--;
		if(keystate.IsDown() == 1 && Menu < NUM_EMENU_ITEMS - 1)Menu++;
		if(keystate.IsEnter()){
			Game->InitList();
			TaskManager->clear();
			switch(Menu){
				case BACK_TITLE:
					TaskManager->add(new CPrepareTitle());
					break;
				case SAVE_REPLAY:
					TaskManager->add(new CWriteReplay());
					break;
			}
		}
	}
	PrevInput = (keystate.IsUp() || keystate.IsDown() || keystate.IsEnter());
}

void CGameOver::Draw(){
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 64);
	DrawGraph(0, 0, filter, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	DrawString(100, 200, "タイトルに戻る", Menu == BACK_TITLE ? White : Gray);
	DrawString(100, 230, "リプレイを保存する", Menu == SAVE_REPLAY ? White : Gray);
}
//=====================================================================//
CEnding::CEnding()
: CScene()
{
	Game->InitList();
}

void CEnding::Update(){
	Time++;
	if(Time > 300){
		if(Game->State.ReplayMode){
			TaskManager->clear();
			Game->InitList();
			Game->State.ReplayMode = false;
			Game->KeyManager.Init();
			TaskManager->add(new CReadReplay());
		}
		else{
			TaskManager->add(new CWriteReplay());
			TaskManager->clear();
			return;
		}
	}
}

void CEnding::Draw(){
	DrawString(170,200, "fin.", White);
}