#include"CWarp.h"

#define MODEL_WARP "res\\Gate\\Gate.obj","res\\Gate\\Gate.mtl"
#define GATE_TIME 120 //ゲートが完全に開くまでの時間
#define GATE_IDLETIME 120 //ゲートが完全に開いてから閉じるまでの時間

//静的メンバ変数の定着
CModel CWarp::msModel;

CWarp::CWarp(EEnemyType type)
	:mGateTime(0)
	,mEnemyType(type)
{
	
	//モデルポインタの設定
	mpModel = &msModel;
	
}

void CWarp::Update()
{
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	if (mMaxGateFrag == false)
	{
		if (GATE_TIME >= mGateTime)
		{
			if (mEnemyType==EEnemyType::BOSS)
			{
				//ゲートが最大まで開いていなかったら広げる
				mScale = mScale + CVector(0.3f, 0.3f, 0.3f);
				mGateTime++;
			}
			else
			{
				//ゲートが最大まで開いていなかったら広げる
				mScale = mScale + CVector(0.05f, 0.05f, 0.05f);
				mGateTime++;
			}
			

		}
		else
		{
			switch (mEnemyType)
			{
			case EEnemyType::ENEMY1:
			{
				CEnemy1* enemy = new CEnemy1(CVector(0.0f, 0.0f, 0.0f));
				enemy->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}

			case EEnemyType::ENEMY2:
			{
				CEnemy2* enemy = new CEnemy2(CVector(0.0f, 0.0f, 0.0f));
				enemy->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}

			case EEnemyType::ENEMY3:
			{
				CEnemy3* enemy = new CEnemy3(CVector(0.0f, 0.0f, 0.0f));
				enemy->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}
			case EEnemyType::ENEMY4:
			{
				CEnemy4* enemy = new CEnemy4(CVector(0.0f, 0.0f, 0.0f));
				enemy->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}
			case EEnemyType::ENEMY5:
			{
				CEnemy5* enemy = new CEnemy5(CVector(0.0f, 0.0f, 0.0f));
				enemy->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}
			case EEnemyType::BOSS:
			{
				CEnemySpawner::Instance()->SetBossFrag(true);
				CBoss::Instance();
				CBoss::Instance()->Position(mPosition);
				mMaxGateFrag = true;
				mGateTime = 0;
				break;
			}
			
			//return;
			}
		}


	}
	else
	{
		if (mGateIdleFrag == false)
		{
			//ゲートが最大まで開いたら2秒間開いたままにする
			if (GATE_IDLETIME>= mGateTime)
			{
				mGateTime++;
			}
			else
			{
				mGateTime = 0;
				mGateIdleFrag = true;
			}
		}
		if (mGateIdleFrag == true)
		{
			if (mEnemyType == EEnemyType::BOSS)
			{
				//ゲートが最大まで開いたら閉じて消えるようにする
				if (GATE_TIME / 4.2 >= mGateTime)
					{
					//ゲートを閉じる
					mScale = mScale + CVector(-1.0f, -1.0f, -1.0f);
					mGateTime++;
				}
				else
				{
					mEnabled = false;
				}
			}
			else
			{
				//ゲートが最大まで開いたら閉じて消えるようにする
				if (GATE_TIME / 2.1 >= mGateTime)
				{
					//ゲートを閉じる
					mScale = mScale + CVector(-0.2f, -0.2f, -0.2f);
					mGateTime++;

				}
				else
				{
					mEnabled = false;
				}
			}
			
		}
		
	}
	
	CTransform::Update();
	mRotation = mRotation + (CVector(0.0f, 0.0f, 1.0f));
}

void CWarp::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_WARP);
	}
}


