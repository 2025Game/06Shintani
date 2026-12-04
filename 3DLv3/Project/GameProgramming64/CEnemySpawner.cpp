#include"CEnemySpawner.h"
#include"CWarp.h"
#include <iostream>
#define SPAWNTIME 600//生成の間隔時間


//スポナーのインスタンス
CEnemySpawner* CEnemySpawner::mpInstance = nullptr;


CEnemySpawner::CEnemySpawner()
	:mTime(SPAWNTIME)
{
	
}
// インスタンスの取得
CEnemySpawner * CEnemySpawner::Instance()
{
	if (mpInstance == nullptr)
	{
		mpInstance = new CEnemySpawner();
		//printf("追加");
	}
	return mpInstance;
}

void CEnemySpawner::Update()
{
	if (mTime <= 0)
	{
		if (mSpawnFrag == false)
		{
			Spawn();
			mTime = SPAWNTIME;
			//printf("敵がスポーンした");
		}
		
	}

	mTime--;
}

void CEnemySpawner::Spawn()
{
	int r= rand() % 99+1;//1～100のランダムな数字を呼び出す
	
	if (r >= 1 && r <= 20)//数字が1から20だった場合は
	{
		
		//ワープ先でEnemy1を呼ぶ
		CWarp* warp = new CWarp(EEnemyType::ENEMY1);
		warp->Scale(CVector(5.0f, 5.0f, 5.0f));
		warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
		CVector warpPos = warp->Position();
		
		//printf("Enemy1が呼ばれた:%d\n",r);
		
	}
	if (r >= 21 && r <= 40)//数字が21から40だった場合は
	{
		//ワープ先でEnemy2を呼ぶ
		CWarp* warp = new CWarp(EEnemyType::ENEMY2);
		warp->Scale(CVector(5.0f, 5.0f, 5.0f));
		warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
		CVector warpPos = warp->Position();
		
		//printf("Enemy2が呼ばれた:%d\n",r);
		
	}
	if (r >= 41 && r <= 60)//数字が41から60だった場合は
	{
		//ワープ先でEnemy3を呼ぶ
		CWarp* warp = new CWarp(EEnemyType::ENEMY3);
		warp->Scale(CVector(5.0f, 5.0f, 5.0f));
		warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
		CVector warpPos = warp->Position();
		
		//printf("Enemy3が呼ばれた:%d\n",r);
		
	}
	if (r >= 61 && r <= 80)//数字が61から80だった場合は
	{
		//ワープ先でEnemy4を呼ぶ
		CWarp* warp = new CWarp(EEnemyType::ENEMY4);
		warp->Scale(CVector(5.0f, 5.0f, 5.0f));
		warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
		CVector warpPos = warp->Position();
		
		//printf("Enemy4が呼ばれた:%d\n",r);
		
	}
	if (r >= 81 && r <= 100)//数字が81から100だった場合は
	{
		//ワープ先でEnemy5を呼ぶ
		CWarp* warp = new CWarp(EEnemyType::ENEMY5);
		warp->Scale(CVector(5.0f, 5.0f, 5.0f));
		warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
		CVector warpPos = warp->Position();
		
		//printf("Enemy5が呼ばれた:%d\n",r);
	}
	
}

void CEnemySpawner::SetSpawnFrag(bool frag)
{
	mSpawnFrag = frag;
}

