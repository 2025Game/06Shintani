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
	//ボススポーン
	void BossSpawn();
	//ボスの技用スポーン
	void BossSkillSpawn();
	//敵が増えたことを知らせる
	void EnemyAdd();
	//敵がいなくなったことを知らせる
	void EnemyRemove();
	//ボスフラグの取得
	bool GetBossSpawnFrag();
	//ボスフラグの変更
	void SetBossFrag(bool frag);
private:
	//スポナーのインスタンス
	static CEnemySpawner* mpInstance;
	bool mSpawnFrag=false;
	int mTime;//スポーン間隔
	int mEnemys;//現在存在している敵の数
	//ボスが出現できるかのフラグ
	bool mBossSpawnFrag = false;
};

#endif // !CENEMY_SPAWNER

