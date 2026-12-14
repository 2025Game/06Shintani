#ifndef CENEMY_SPAWNER
#define CENEMY_SPAWNER

#include "CTaskManager.h"


class CEnemySpawner :public CTaskManager
{
public:

	CEnemySpawner();
	//更新
	void Update();
	//インスタンスの取得
	static CEnemySpawner* Instance();
	//敵をスポーンさせる
	void Spawn();
	//スポーンフラグのセット
	void SetSpawnFrag(bool frag);
	//ボスの技用スポーン
	void BossSkillSpawn();

private:
	//スポナーのインスタンス
	static CEnemySpawner* mpInstance;
	bool mSpawnFrag=false;
	int mTime;//スポーン間隔
	
};

#endif // !CENEMY_SPAWNER

