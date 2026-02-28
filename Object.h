#ifndef ___Class_Object
#define ___Class_Object

namespace Game{

	// 更新、描画処理を行うインターフェイス
	class Object{
	public:
		virtual void Update() = 0;
		virtual void Draw() = 0;
	};

}
#endif