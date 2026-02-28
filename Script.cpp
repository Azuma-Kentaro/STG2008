#include"DxLib.h"
#include "Game.h"
#include "Script.h"
#include "Enemy.h"
#include "Boss.h"
#include "Scene.h"
#include <boost/tokenizer.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/lambda/construct.hpp>
#include <fstream>
#include"Game.h" 
using namespace std;
using boost::lexical_cast;
using boost::lambda::new_ptr;
extern int BackGround;
extern CGame* Game;
//============================================================//
const static string ENEMY_KIND[] = {
	"EnemyL1",
	"EnemyL2",
	"EnemyL3",
	"EnemyL4",
	"EnemyL5",
	"EnemyL6",
	"EnemyL7",
	"EnemyL8",
	"EnemyL9",
	"EnemyL10",
	"EnemyL11",
	"EnemyL12",
	"EnemyL13",
	"EnemyL14",
	"EnemyL15"
};

const static NEW_ENEMY_FUNC ENEMY_FUNC[] = {
	new_ptr<CEnemyL1>(),
	new_ptr<CEnemyL2>(),
	new_ptr<CEnemyL3>(),
	new_ptr<CEnemyL4>(),
	new_ptr<CEnemyL5>(),
	new_ptr<CEnemyL6>(),
	new_ptr<CEnemyL7>(),
	new_ptr<CEnemyL8>(),
	CEnemyL9::NEW,
	new_ptr<CEnemyL10>(),
	new_ptr<CEnemyL11>(),
	new_ptr<CEnemyL12>(),
	new_ptr<CEnemyL13>(),
	new_ptr<CEnemyL14>(),
	new_ptr<CEnemyL15>()
};

//============================================================//
CScript::CScript(string file)
: Wait(0), CommandIndex(0)
{
	ifstream ifs(file.c_str());
	
	//型宣言
	typedef boost::tokenizer<boost::char_separator<char>> csv_tokenizer;
	//区切りクラス
	boost::char_separator<char> sep(",");
	//解析対象
	string line;

	bool comment = false;

	//全内容を読み込み
	while(ifs && getline(ifs, line)){
	//一行ごとの処理内容
		string command;
		string param0;
		string param1;
		string param2;
		//解析クラス
		csv_tokenizer tokens(line, sep);

		csv_tokenizer::iterator i = tokens.begin();
		
		//第1パラメータ（コマンドの種類）
		if(i != tokens.end()){
			command = *i;
			++i;
		}
		//第2パラメータ
		if(i != tokens.end()){
			param0 = *i;
			++i;
		}
		//第3パラメータ
		if(i != tokens.end()){
			param1 = *i;
			++i;
		}
		//第4パラメータ
		if(i != tokens.end()){
			param2 = *i;
			++i;
		}

		//コメント処理
		if(command == "*/") comment = false;   else 
		if(command == "/*") comment = true;
		if(comment) continue;

		//敵の処理
		if(command == "enemy"){
			for(int j = 0; j < 15 ; j++){
				if(param0 == ENEMY_KIND[j]){
					Command.push_back(
						new CEnemyCommand(ENEMY_FUNC[j],
							lexical_cast<double>(param1),
							lexical_cast<double>(param2)
						)
					);
					break;
				}
			}
		}
		else if(command == "back"){
			Command.push_back(new CBGCommand(param0));
		}
		else if(command == "wait"){
			Command.push_back(new CWaitCommand(this, lexical_cast<int>(param0)));
		}
		else if(command == "Boss"){
			Command.push_back(new CBossCommand(lexical_cast<int>(param0)));
		}
		else if(command == "End"){
			Command.push_back(new CEndCommand());
		}
	}
}

void CScript::Init(){
	CommandIndex = 0;
	Wait = 0;
}

void CScript::Run(){
	if(Wait > 0) Wait--;

	while(CommandIndex < (int)Command.size() && Wait == 0){
		Command[CommandIndex]->Run();

		CommandIndex++;
	}
}

//==============================================================//
CWaitCommand::CWaitCommand(CScript *script, int wait)
: Script(script), Wait(wait)
{}

void CWaitCommand::Run(){
	Script->SetWait(Wait);
}

//==============================================================//
CEnemyCommand::CEnemyCommand(NEW_ENEMY_FUNC func, double x, double y)
: Func(func), X(x), Y(y)
{}

extern CGame* Game;
void CEnemyCommand::Run(){
	Game->EnemyList.add(Func(X, Y));
}
//==============================================================//
CBGCommand::CBGCommand(std::string imagename)
: ImageName(imagename)
{}

void CBGCommand::Run(){
	BackGround = LoadGraph(ImageName.c_str());
}
//==============================================================//
CBossCommand::CBossCommand(int stagenum)
: StageNum(stagenum)
{}

void CBossCommand::Run(){
	Game->Script->Pause();
	switch(StageNum){
		case 1:
			Game->SceneList.add(new CConversation1());
			break;
		case 2:
			Game->SceneList.add(new CConversation2());
			break;
		case 3:
			Game->SceneList.add(new CConversation3());
	}
}

//===========================================================//
CEndCommand::CEndCommand()
{}

void CEndCommand::Run(){
	Game->SceneList.add(new CEnding());
}