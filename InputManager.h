#if !defined(___Class_InputManger)
#define		 ___Class_InputManger

#include <string>
#include <list>
#include <boost/pool/pool_alloc.hpp>
#include <boost/tuple/tuple.hpp>

class Key{
public:
	static const unsigned int Up = 1;
	static const unsigned int Down = 2;
	static const unsigned int Left = 4;
	static const unsigned int Right = 8;
	static const unsigned int Bom = 16;
	static const unsigned int Shot = 32;
	static const unsigned int Slow = 64;
	static const unsigned int Enter = 128;
	static const unsigned int Pause = 256;
	static const unsigned int RecKey = 255;
};

class RawInputManager{
protected:
	unsigned int _input; //内部のキー入力
public:
	void Update();

	unsigned int getInput() const{ return _input;}
	bool IsUp() const{return (_input & Key::Up) != 0;}
	bool IsDown() const{return (_input & Key::Down) != 0;}
	bool IsLeft() const{return (_input & Key::Left) != 0;}
	bool IsRight() const{return (_input & Key::Right) != 0;}
	bool IsBom() const{return (_input & Key::Bom) != 0;}
	bool IsShot() const{return (_input & Key::Shot) != 0;}
	bool IsSlow() const{return (_input & Key::Slow) != 0;}
	bool IsEsc() const{return (_input & Key::Pause) != 0;}
	bool IsEnter() const{return (_input & Key::Enter) != 0;}
};

class InputManager : RawInputManager{
	typedef boost::tuples::tuple<unsigned int, unsigned int> frame; // 時間と状態の要素で構成される
	typedef std::list<frame, boost::pool_allocator<frame> > list;

	int seed;		//乱数の種

	list _log; // 記録ログ
	list::iterator _it; // リプレイ中の現在位置
	
public:
	// ポーズ中は更新しない
	void Update(unsigned int nowtime); // RePlayまたはRawInputMangerから読み込む
	
	void Init(){ _log.clear(); }
	
	void setSeed(int _seed){ seed = _seed;}
	int getSeed() const{ return seed;}
	
	void Save(std::string path);		// リプレイの書き出し
	void Load(std::string path);		// リプレイの読み込み
};

#endif