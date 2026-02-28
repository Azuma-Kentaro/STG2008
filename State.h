#if !defined(___Class_State)
#define		 ___Class_State

class CState{
	int Score;	//スコア
	int PlayerNum;	//プレイヤー数
	int Power;	//パワー
public:
	CState();
	int PlayerType;	//機体の種類
	bool ReplayMode; // true:リプレイ再生

	void InitState(int i);
	void Draw() const;

	void AddScore(int score);
	void AddPlayerNum();
	void DecPlayerNum();
	void AddPower(int power);
	void DecPower(int power);

	void SetPower(int power);
	int  GetPower() const;
	int  GetPlayerNum() const; 
};

#endif