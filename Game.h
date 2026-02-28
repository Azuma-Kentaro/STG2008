#if !defined(___Class_Game)
#define		 ___Class_Game

#include"Task.h"
#include"MyShip.h"
#include"Manager.h"
#include"State.h"
#include"ResourceStore.h"
#include"InputManager.h"
#include"Script.h"

class CGame{
public:
	bool Pause;
	bool ExitFlag;
	bool BombActive;
	CScript* Script;
	CMyShip* MyShip;
	
	RawInputManager input; // 新キーボード管理クラス
	CKeyManager KeyManager;	//キーボード管理
	
	CResourceStore Resource;//リソース管理（画像、音楽）
	CState State;			//ステータス

	//タスクリスト
	CTaskManager MyShipList, ShotList, BeamList, BulletList, EnemyList, ItemList, BombList, LaserList, OptionList, EffectList;
	CTaskManager SceneList;
	//コンストラクタ,デストラクタ
	CGame();
	~CGame();

	void Run();
	void Update();
	void Draw();

	void InitList();	//リストを全初期化
	void MakePlayer();

	void SetMyShip(CMyShip* p){ MyShip = p; }
	CMyShip* GetMyShip(){ return MyShip; }
};

#endif