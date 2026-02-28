#ifndef ___Class_Scene
#define ___Class_Scene

#include"Task.h"
#include"Script.h"
#include<string>
#include<list>

class CScene;
class CPrepareTitle;	//タイトルの準備
class CTitle;			//タイトル画面１　エンター押す。
class CTitleMenu;		//タイトル画面２　項目選択 
class CReadReplay;		//リプレイ画面（再生時）
class CWriteReplay;		//リプレイ画面（保存時）
class CPlayerSelect;	//機体選択
class CPause;			//ポーズ
class CGameOver;		//ゲームオーバー
class CStage;			//ステージ（基底）
class CConversation;	//会話（基底）
class CPrepareStage1;	//１面準備
class CStage1;			//１面
class CEnding;			//エンディング


//ローディングを行う関数オブジェクトクラス
class CLoadTitle;
class CLoadStage1;

class CScene : public CTask{
protected:
	int Count;
	int Menu;
	bool PrevInput;
public:
	CScene();
};

class CLoadTitle{
	CPrepareTitle* P;
public:
	CLoadTitle(CPrepareTitle* p);
	void operator()();
};

class CPrepareTitle : public CScene{
	CLoadTitle load;
public:
	bool Loading;
	CPrepareTitle();
	virtual void Update();
	virtual void Draw();
};

class CTitle : public CScene{
public:
	CTitle();
	virtual void Update();
	virtual void Draw();
};

class CTitleMenu : public CScene{
public:
	CTitleMenu();
	virtual void Update();
	virtual void Draw();
};

class CReadReplay : public CScene{
protected:
	bool Exist[22];		//リプレイファイルが存在するか。
public:
	static std::string Selected;	//選んだファイルの名前
	CReadReplay();
	virtual void Update();
	virtual void Draw();
};

class CWriteReplay : public CScene{
protected:
	bool Exist[22];		//リプレイファイルが存在するか。
	bool NowWriting;	//書き込み中
public:
	CWriteReplay();
	std::string Selected;
	virtual void Update();
	virtual void Draw();
};

class CPlayerSelect : public CScene{
public:
	CPlayerSelect();
	virtual void Update();
	virtual void Draw();

};

class CLoadStage1{
	CPrepareStage1* P;
public:
	CLoadStage1(CPrepareStage1* p);
	void operator()();
};

class CPrepareStage1 : public CScene{
	CLoadStage1 load;
public:
	bool Loading;
	CPrepareStage1();
	virtual void Update();
	virtual void Draw();

};

class CStage : public CScene{
protected:
public:
	CStage();
	virtual void Update();
	virtual void Draw();
};

class CConversation : public CScene{
protected:
	CBossDisplay* Boss;
	int Ptr;
	std::string StageTalk[10];
public:
	CConversation();
	virtual ~CConversation();
	virtual void Draw();
};

class CConversation1 : public CConversation{
public:
	CConversation1();
	virtual void Update();
};

class CConversation2 : public CConversation{
public:
	CConversation2();
	virtual void Update();
};
class CConversation3 : public CConversation{
public:
	CConversation3();
	virtual void Update();
};


class CPause : public CScene{
public:
	CPause();
	virtual ~CPause();
	virtual void Update();
	virtual void Draw();
	
};

class CGameOver : public CScene{
public:
	CGameOver();
	virtual ~CGameOver();
	virtual void Update();
	virtual void Draw();
};

class CEnding : public CScene{
	int Time;
public:
	CEnding();
	virtual void Update();
	virtual void Draw();
};


#endif