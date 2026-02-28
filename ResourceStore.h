#if !defined(___Class_ResourceStore)
#define		 ___Class_ResourceStore
#include<vector>
#include"DxLib.h"
class CResourceStore{
public:
	typedef std::vector<int> Store;
protected:
	Store PlayerGraphics;	//自機関連(自機、ショット、サブショット、オプション)
	Store BackGrounds;		//背景のグラフィック
	Store EnemyGraphics;	//敵のグラフィック
	Store BulletGraphics;	//弾のグラフィック
	Store ItemGraphics;		//アイテムのグラフィック
	Store EffectGraphics;	//エフェクトのグラフィック
	Store Sounds;		//サウンドハンドル

public:
	CResourceStore();
	CResourceStore(const CResourceStore& s);	//コピーコンストラクタ

	void SetPlayerGraphicHandle(int i)		{ PlayerGraphics.push_back(i);	}
	void SetBackGround(int i)			{ BackGrounds.push_back(i);		}
	void SetEnemyGraphicHandle(int i)	{ EnemyGraphics.push_back(i);	}
	void SetBulletGraphicHandle(int i)	{ BulletGraphics.push_back(i);	}
	void SetItemGraphicHandle(int i)	{ ItemGraphics.push_back(i);	}
	void SetEffectGraphicHandle(int i)	{ EffectGraphics.push_back(i);	}
	void SetSoundHandle(int i)			{ Sounds.push_back(i);			}
	int GetPlayerGraphicHandle(int i)const	{ return PlayerGraphics[i];	}
	int GetEnemyGraphicHandle(int i) const	{ return EnemyGraphics[i];	}
	int GetBulletGraphicHandle(int i) const	{ return BulletGraphics[i];	}
	int GetItemGraphicHandle(int i) const	{ return ItemGraphics[i];	}
	int GetEffectGraphicHandle(int i) const	{ return EffectGraphics[i];	}
	int GetSoundHandle(int i) const			{ return Sounds[i];			}

	//中身の解放
	void Release(){	InitGraph();	}

};


#endif