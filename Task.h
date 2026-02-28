#if !defined(___Class_Task)
	#define  ___Class_Task

#include <list>
#include <boost/pool/pool_alloc.hpp>
;
class CTask;
class CTaskManager;

class CTask{
protected:
	CTaskManager* TaskManager; //タスクリストへのポインタ(管理クラスへの関連付け)
public:
	//boost::poolを内部から呼び出している。
	void* operator new(size_t t);
	void operator delete(void* p);

	//更新
	//派生クラスでオーバーライド
	virtual void Update();

	//描画
	//派生クラスでオーバーライド
	virtual void Draw() = 0;

	//コンストラクタ、デストラクタ
	CTask(CTaskManager* task_manager) : TaskManager(task_manager){}
	virtual ~CTask(){}
};

class CTaskManager{
public:
	typedef std::list<CTask*, boost::fast_pool_allocator<CTask*> > List;
	typedef List::iterator iterator;
private:
	// タスクの全消去
	bool TaskClear;
	// Active Task List
	List TaskList;
	// 追加リスト
	List AddList;
	// 削除リスト
	List DeleteList;
public:
	//コンストラクタ
	CTaskManager() : TaskClear(false){}

	//タスクの数
	int GetNumActiveTask() const{	return TaskList.size();	}

	//全タスクの消去
	void clear(){ TaskClear = true; }

	// 要素の追加と削除
	void add(CTask* item){ AddList.push_back(item); }
	void remove(CTask* item){ DeleteList.push_back(item); }

	// 要素が存在するか
	bool IsItem(CTask* item) const;

	//アクティブリストが空かどうか
	bool Empty() { return TaskList.empty(); }

	void Update();
	void Draw();

	iterator begin(){return TaskList.begin();}
	iterator end(){return TaskList.end();}
};

#endif