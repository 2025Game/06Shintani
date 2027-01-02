#include"CEnemySpawner.h"
#include"CWarp.h"
#include <iostream>
#define SPAWNTIME 600//生成の間隔時間
#define BOSSDISTANCE 30//ボスとの距離
#define MAX_ENEMY 5//最大敵数
//スポナーのインスタンス
CEnemySpawner* CEnemySpawner::mpInstance = nullptr;


CEnemySpawner::CEnemySpawner()
	:mTime(SPAWNTIME)
	,mEnemys(0)
{
	//ゲーム開始時に一体スポーンさせる
	Spawn();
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
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	if (mTime <= 0)
	{
		if (mSpawnFrag == false)
		{
			if (mEnemys <= MAX_ENEMY)
			{
				Spawn();
				mTime = SPAWNTIME;
				//printf("敵がスポーンした");
				//存在している敵数を１増やす
				EnemyAdd();
			}
			
		}
		
	}

	mTime--;
}

void CEnemySpawner::Spawn()
{
	int r= rand() % 100+1;//1～100のランダムな数字を呼び出す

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

void CEnemySpawner::BossSpawn()
{
	CWarp* warp = new CWarp(EEnemyType::BOSS);
	warp->Scale(CVector(5.0f, 5.0f, 5.0f));
	warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
	CVector warpPos = warp->Position();
}

void CEnemySpawner::BossSkillSpawn()
{
	//4回繰り返す
	for (int i = 1; i < 5; i++)
	{
		if (mEnemys <= MAX_ENEMY)
		{
			int r = rand() % 5 + 1;
			//存在している敵数を１増やす
			EnemyAdd();
			switch (r)
			{
			case 1:
			{
				//ワープ先でEnemy1を呼ぶ
				CWarp* warp = new CWarp(EEnemyType::ENEMY1);
				warp->Scale(CVector(5.0f, 5.0f, 5.0f));
				//iが2以下だったらボスから見て左の方に生成する
				if (i <= 2)
				{
					warp->Position(CBoss::Instance()->Position() + CVector(i * BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
				}
				//2以上だったらボスから見て右の方に生成する
				else
				{
					if (i == 3)
					{
						warp->Position(CBoss::Instance()->Position() + CVector(-BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
					else
					{
						warp->Position(CBoss::Instance()->Position() + CVector(2 * -BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
				}

				warp->Rotation(CBoss::Instance()->Rotation());
				CVector warpPos = warp->Position();
				break;
			}
			case 2:
			{
				//ワープ先でEnemy2を呼ぶ
				CWarp* warp = new CWarp(EEnemyType::ENEMY2);
				warp->Scale(CVector(5.0f, 5.0f, 5.0f));
				//iが2以下だったらボスから見て左の方に生成する
				if (i <= 2)
				{
					warp->Position(CBoss::Instance()->Position() + CVector(i * BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
				}
				//2以上だったらボスから見て右の方に生成する
				else
				{
					//３の場合
					if (i == 3)
					{
						warp->Position(CBoss::Instance()->Position() + CVector(-BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
					//４の場合
					else
					{
						warp->Position(CBoss::Instance()->Position() + CVector(2 * -BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
				}

				warp->Rotation(CBoss::Instance()->Rotation());
				CVector warpPos = warp->Position();
				break;
			}
			case 3:
			{
				//ワープ先でEnemy3を呼ぶ
				CWarp* warp = new CWarp(EEnemyType::ENEMY3);
				warp->Scale(CVector(5.0f, 5.0f, 5.0f));
				//iが2以下だったらボスから見て左の方に生成する
				if (i <= 2)
				{
					warp->Position(CBoss::Instance()->Position() + CVector(i * BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
				}
				//2以上だったらボスから見て右の方に生成する
				else
				{
					//３の場合
					if (i == 3)
					{
						warp->Position(CBoss::Instance()->Position() + CVector(-BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
					//４の場合
					else
					{
						warp->Position(CBoss::Instance()->Position() + CVector(2 * -BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
				}

				warp->Rotation(CBoss::Instance()->Rotation());
				CVector warpPos = warp->Position();
				break;
			}
			case 4:
			{
				//ワープ先でEnemy4を呼ぶ
				CWarp* warp = new CWarp(EEnemyType::ENEMY4);
				warp->Scale(CVector(5.0f, 5.0f, 5.0f));
				//iが2以下だったらボスから見て左の方に生成する
				if (i <= 2)
				{
					warp->Position(CBoss::Instance()->Position() + CVector(i * BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
				}
				//2以上だったらボスから見て右の方に生成する
				else
				{
					//３の場合
					if (i == 3)
					{
						warp->Position(CBoss::Instance()->Position() + CVector(-BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
					//４の場合
					else
					{
						warp->Position(CBoss::Instance()->Position() + CVector(2 * -BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
				}

				warp->Rotation(CBoss::Instance()->Rotation());
				CVector warpPos = warp->Position();
				break;
			}
			case 5:
			{
				//ワープ先でEnemy5を呼ぶ
				CWarp* warp = new CWarp(EEnemyType::ENEMY5);
				warp->Scale(CVector(5.0f, 5.0f, 5.0f));
				//iが2以下だったらボスから見て左の方に生成する
				if (i <= 2)
				{
					warp->Position(CBoss::Instance()->Position() + CVector(i * BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
				}
				//2以上だったらボスから見て右の方に生成する
				else
				{
					//３の場合
					if (i == 3)
					{
						warp->Position(CBoss::Instance()->Position() + CVector(-BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
					//４の場合
					else
					{
						warp->Position(CBoss::Instance()->Position() + CVector(2 * -BOSSDISTANCE, 0.0f, 0.0f) * CBoss::Instance()->Matrix());
					}
				}

				warp->Rotation(CBoss::Instance()->Rotation());
				CVector warpPos = warp->Position();
				break;
			}
			}
		}
		
	}

}

void CEnemySpawner::EnemyAdd()
{
	//存在している敵数を１増やす
	mEnemys += 1;
}

void CEnemySpawner::EnemyRemove()
{
	//存在している敵数を１減らす
	mEnemys -= 1;
}

bool CEnemySpawner::GetBossSpawnFrag()
{
	return mBossSpawnFrag;
}

void CEnemySpawner::SetBossFrag(bool frag)
{
	mBossSpawnFrag = frag;
}




