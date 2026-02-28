#ifndef ___Class_Scene
#define ___Class_Scene

/*
 * アクセサーなどの非常にシンプルなメソッドは
 * 自動インライン化を期待してヘッダーに直接宣言する。
 */
 
namespace Game{
namespace Scene{

class Scene;
class SceneManager;

class Scene{
private:
	// シーンの経過時間 ポーズなどは一切考慮しない
	int Count;

public:
	// コンストラクタ
	Scene() : Count(0){}

	// デコンストラクタ
	virtual ~Scene(){};

	// シーンの経過時間 ポーズなどは一切考慮しない
	int getCount() const{ return Count;}

	/* 派生クラスのUpdateメソッドは
	 *     Scene::Update();
	 * を使用して処理を移譲すること。*/
	virtual void Update(){ Count++; }
	
	virtual void Draw() = 0;
};

// シングルトン
class SceneManager{
private:
	Scene* now;
	Scene* next;

	// シングルトン用宣言
	SceneManager(){}
public:
	static SceneManager& getManager();
	
	void Update();
	void Draw(){ now->Draw(); }
	void Change(Scene* _next){ next = _next; }
};

} // namespace Scene
} // namespace Game

#endif