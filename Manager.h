#if !defined(___HEADER_Manager)
#define		 ___HEADER_Manager

#include <string>
#include <list>
#include <boost/pool/pool_alloc.hpp>
#include <boost/tuple/tuple.hpp>

typedef boost::tuples::tuple<size_t, int> frame; // 時間と状態の要素で構成される
typedef std::list<frame, boost::pool_allocator<frame> > list;

class KeyState{
private:
	int _state;
public:
	KeyState(int state) : _state(state){}
	bool IsUp();
	bool IsDown();
	bool IsLeft();
	bool IsRight();
	bool IsBom();
	bool IsShot();
	bool IsSlow();
	bool IsEsc();
	bool IsEnter();
};

class CKeyManager{
private:
	int _input;		//内部のキー入力
	int seed;		//乱数の種
	size_t played_time; // ポーズを除いた経過フレーム数

	list _log; // 記録ログ
	list::iterator _iterator; // リプレイ中の現在位置
public:
	void Init();
	void Update(); // システムから情報を読み込む

	KeyState getInput() { return KeyState(_input); }

	void TimeInit() { played_time = 0;}

	void setSeed(int _seed){ seed = _seed;}
	int getSeed(){ return seed;}

	void Save(std::string path);		// 外部へのリプレイの書き出し
	void Load(std::string path);		// 外部からのリプレイの読み込み
};

#endif