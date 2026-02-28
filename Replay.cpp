#include"Replay.h"
#include"State.h"
#include"DxLib.h"
#include <boost/filesystem/path.hpp>
#include <boost/filesystem/operations.hpp>
#include <boost/filesystem/fstream.hpp>
#include <boost/tokenizer.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/lambda/construct.hpp>
#include <fstream>
using namespace std;
using boost::lexical_cast;
using boost::lambda::new_ptr;
namespace fs = boost::filesystem;

extern CState* State;

enum{ UP, DOWN, LEFT, RIGHT, SHIFT, Z, X, ESC, END};


string ReplayFile[22] = 
{
	"Replay1.rep", "Replay2.rep",
	"Replay3.rep", "Replay4.rep",
	"Replay5.rep", "Replay6.rep",
	"Replay7.rep", "Replay8.rep",
	"Replay9.rep", "Replay10.rep", 
	"Replay11.rep", "Replay12.rep", 
	"Replay13.rep", "Replay14.rep", 
	"Replay15.rep", "Replay16.rep", 
	"Replay17.rep", "Replay18.rep", 
	"Replay19.rep", "Replay20.rep", 
	"Replay21.rep", "Replay22.rep" 
};

CReplay::CReplay()
: Ptr(0)
{
	for(int i = 0; i < 30000; i++){
		for(int j = 0; j < 9; j++)
			Input[i][j] = 0;
	}
}

//外部入力をリプレイデータとして保存
void CReplay::SetData(){
	Input[Ptr][UP] = KeyBuf[KEY_INPUT_UP];
	Input[Ptr][DOWN] = KeyBuf[KEY_INPUT_DOWN];
	Input[Ptr][LEFT] = KeyBuf[KEY_INPUT_LEFT];
	Input[Ptr][RIGHT] = KeyBuf[KEY_INPUT_RIGHT];
	Input[Ptr][SHIFT] = KeyBuf[KEY_INPUT_LSHIFT];
	Input[Ptr][Z] = KeyBuf[KEY_INPUT_Z];
	Input[Ptr][X] = KeyBuf[KEY_INPUT_X];
	Input[Ptr][ESC] = KeyBuf[KEY_INPUT_ESCAPE];
	//Input[Ptr][RETURN] = KeyBuf[KEY_INPUT_RETURN];
	Ptr++;
}

//リプレイ再生時の処理
void CReplay::GetData(){
	KeyBuf[KEY_INPUT_UP]		= Input[Ptr][UP];
	KeyBuf[KEY_INPUT_DOWN]		= Input[Ptr][DOWN];
	KeyBuf[KEY_INPUT_LEFT]		= Input[Ptr][LEFT];
	KeyBuf[KEY_INPUT_RIGHT]		= Input[Ptr][RIGHT];
	KeyBuf[KEY_INPUT_LSHIFT]	= Input[Ptr][SHIFT];
	KeyBuf[KEY_INPUT_Z]			= Input[Ptr][Z];
	KeyBuf[KEY_INPUT_X]			= Input[Ptr][X];
	KeyBuf[KEY_INPUT_ESCAPE]	= Input[Ptr][ESC];
	//KeyBuf[KEY_INPUT_RETURN]	= Input[Ptr][RETURN];
	Ptr++;
}

CReplayManager::CReplayManager()
: Ptr(0)
{}

void CReplayManager::Out(string file)
{
	
		fs::path target(file);
		fs::ofstream f(target);
//ステータスの出力
		f << "TYPE," << State->PlayerType << ",\n";
		f << "SEED," << Seed <<"\n";
//キー入力の出力
		for(int j = 0; j < 6; j++){	//ステージ数だけ
			f << "STAGE," << j <<"\n";
			for(int k = 0; k < 30000; k++){	//配列分だけ
				for(int l = 0; l < 9; l++){
					f << (int)Replay[j].Input[k][l] << ",";
				}
				f << "\n";
			}
			f << "END,\n";
		}
		f.close();
}

void CReplayManager::In(string file){

	ifstream ifs(file.c_str());	//ストリーム
	
	int linenum = 0;	//行番号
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
		//解析クラス
		csv_tokenizer tokens(line, sep);

		csv_tokenizer::iterator i = tokens.begin();

		if(*i == "TYPE"){
			++i;
			State->InitState((lexical_cast<int>(*i)), true);
			continue;
		}
		else if(*i == "SEED"){
			++i;

			Seed = lexical_cast<int>(*i);
			continue;
		}
		else if(*i == "STAGE"){
			++i;
			Ptr = lexical_cast<int>(*i);
			continue;
		}

		else if(*i == "END"){
			linenum = 0;
			continue;
		}
		else{
			for(int k = 0; k < 9; k++){
				Replay[Ptr].Input[linenum][k] = lexical_cast<int>(*i);
				i++;
			}
		}

		linenum++;
	}
}
