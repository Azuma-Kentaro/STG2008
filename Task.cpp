#include "Task.h"
#include <stdexcept>
#include <algorithm>
#include <boost/pool/pool.hpp>

static const size_t TASK_SIZE = 512;//sizeof(CTask) + sizeof(char)*128; // chunkサイズ
static boost::pool<> task_pool(TASK_SIZE);

void* CTask::operator new(size_t t){
	if(t > TASK_SIZE) throw std::bad_alloc("CTask: Size Over");
	return task_pool.malloc();
}

void CTask::operator delete(void *p){
	memset(p, 0xff, TASK_SIZE); // 内容を初期化する
	task_pool.free(p);
}

void CTask::Update(){}

bool CTaskManager::IsItem(CTask *item) const{
	return (std::find(TaskList.begin(), TaskList.end(), item) != TaskList.end());
}

void CTaskManager::Update(){
	if(TaskClear){	// リストの全消去
		CTaskManager::iterator i = TaskList.begin();
		CTaskManager::iterator end = TaskList.end();
		for(; i!=end; ++i) delete (*i);
		TaskList.clear();
		TaskClear = false;
	}
	else{
		//for_eachで指定した物を削除
		CTaskManager::iterator i = DeleteList.begin();
		CTaskManager::iterator end = DeleteList.end();
		for(; i!=end; ++i){
			TaskList.remove(*i);
			delete *i;
		}
	}
	DeleteList.clear();	

	//for_eachで指定した物を追加
	{
		CTaskManager::iterator i = AddList.begin();
		CTaskManager::iterator end = AddList.end();
		for(; i!=end; ++i) TaskList.push_back(*i);
	}
	AddList.clear();
	

	// 各オブジェクトのUpdateを呼び出す
	{
		CTaskManager::iterator i = TaskList.begin();
		CTaskManager::iterator end = TaskList.end();
		for(; i!=end; ++i) (*i)->Update();
	}
}

void CTaskManager::Draw(){
		// 各オブジェクトのDrawを呼び出す
	CTaskManager::iterator i = TaskList.begin();
	CTaskManager::iterator end = TaskList.end();
	for(; i!=end; ++i) (*i)->Draw();
}