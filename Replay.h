#if !defined(___Class_Replay)
#define		 ___Class_Replay

#include<string>


class CReplay{
public:	
	char Input[30000][8];	//約８分間のキー入力情報
	int Ptr;		//現在の参照先に関する変数

	CReplay();		//通常プレイ
	void GetData();
	void SetData();
	void Reset() { Ptr = 0;}

};


class CReplayManager{
public:
	int Seed;	//乱数の種
	int Ptr;	//ステージ番号をさす
	CReplay Replay[6];
	CReplayManager();
	void SetPtr(int i){ Ptr = i; }
	void Out(std::string file);
	void In(std::string file);
};

#endif