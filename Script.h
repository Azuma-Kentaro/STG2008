#if !defined(___Class_Script)
#define		 ___Class_Script

#include <vector>
#include <string>
#include <boost/function.hpp>
#include "Enemy.h"
using namespace std;

class CCommand{
public:
	virtual void Run()=0;
};

class CScript{
	vector<CCommand*> Command;
	int CommandIndex;
	int Wait;
public:
	CScript(string file);
	void Init();
	void Run();
	void SetWait(int wait) { Wait=wait; }
	void Pause() { Wait=-1; }
	void Resume() { Wait=0; }
};

//待機コマンド
class CWaitCommand : public CCommand{
	CScript* Script;
	int Wait;
public:
	CWaitCommand(CScript* script, int wait);
	virtual void Run();
};

// 敵生成用関数へのポインタ
//typedef CEnemy* (*NEW_ENEMY_FUNC)(int x, int y);
typedef boost::function<CEnemy* (double, double)> NEW_ENEMY_FUNC;

//敵生成コマンド
class CEnemyCommand : public CCommand{
private:
	NEW_ENEMY_FUNC Func;
	double X;
	double Y;
public:
	CEnemyCommand(NEW_ENEMY_FUNC func, double x, double y);
	virtual void Run();
};

class CBGCommand : public CCommand{
protected:
	string ImageName;
public:
	CBGCommand(string imagename);
	virtual void Run();
};

class CBossCommand : public CCommand{
protected:
	int StageNum;
public:
	CBossCommand(int stagenum);
	virtual void Run();
};

class CEndCommand : public CCommand{
public:
	CEndCommand();
	virtual void Run();
};

#endif