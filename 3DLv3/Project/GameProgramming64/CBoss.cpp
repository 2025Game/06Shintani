#include"CBoss.h"
#include"CAimLine.h"
//#define GRAVITY 0.0625f//重力
#define VELOCITY 0.03f	//速度
#define BULLET_TIME 20 //弾のクールタイム
#define HP 50
#define SKILL_TIME 420
#define _USE_MATH_DEFINES
#define ROTATESPEED 0.7//レーザーを撃つときのボスの回転速度
#define DOWNTIME 300 //ボスのダウンが直るまでの時間
#include<math.h>

//ラジアンを度数に変換するための定数
const float RAD_TO_DEG = 180.0f / (float)M_PI;

//モデルデータの指定
#define MODEL_PATH "res\\Boss\\Boss.obj","res\\Boss\\Boss.mtl"
//静的メンバ変数の定着
CModel CBoss::msModel;

CBoss* CBoss::spBoss = nullptr;

CBoss* CBoss::Instance()
{
	if (CGameScene::Ui()->GetBossFrag() == true&&CEnemySpawner::Instance()->GetBossSpawnFrag()==true)
	{
		if (spBoss == nullptr)
		{
			spBoss = new CBoss(CVector(0.0f, 0.0f, 0.0f));
		}
	}
	
	return spBoss;	//インスタンスのポインタを返す
}

CBoss::CBoss(const CVector& pos, const CVector& rot, const CVector& scale)
	:mColliderCapsule1(this, &mCombinedMatrix, CVector(0.0f, 1.0f, 20.0f), CVector(0.0f, 0.0f, -20.0f), 3.0f)
	, mColliderCapsule2(this, &mCombinedMatrix, CVector(21.0f, 1.0f, 4.0f), CVector(-21.0f, 0.0f, 4.0f), 3.0f)
	, mAttackRenge(this, &mCombinedMatrix, CVector(-2.0f, -1.0f, 20.0f), CVector(-4.5f, -2.0f, 0.0f), 40.0f)
	, mHp(HP)
	, mSkillTime(0)
	, mChaseBulletTime(0)
	, mDownTime(0)
	, mpDown(nullptr)
	, mpShield(nullptr)
{

	//モデルポインタの設定
	CCharacter3::mpModel = &msModel;
	mScale = CVector(1.00f, 1.00f, 1.00f);
	//最初は待機状態
	//get()は、unique_ptrが保持しているポインタを取得する関数
	//mpState = mpIdle.get();
	//mpState->Start(this);
	//mState = mpState->State();
	//タグの設定
	Tag(ETag::EBOSS);
	mColliderCapsule1.Tag(ETag::EENEMY);
	mColliderCapsule2.Tag(ETag::EENEMY);
	mAttackRenge.Tag(ETag::EATTACKRANGE);
	//目標地点の設定
	mPoint = mPosition + CVector(0.0f, 0.0f, 100.0f) * mMatrixRotate;
	CGameScene::Ui()->SetHp(EHpType::BOSS_HP, HP);

	//レーザーの予測線を生成しておく
	aim[0] = new CAimLine(this);
	aim[0]->Position(CVector(0.0f, 0.0f, 50.0f) * mMatrix);
	aim[0]->Rotation(mRotation);

	aim[1] = new CAimLine(this);
	aim[1]->Position(CVector(-20.0f, 0.0f, 72.0f) * mMatrix);
	aim[1]->Rotation(mRotation + CVector(0.0f, -50.0f, 0.0f));

	aim[2] = new CAimLine(this);
	aim[2]->Position(CVector(20.0f, 0.0f, 72.0f) * mMatrix);
	aim[2]->Rotation(mRotation + CVector(0.0f, 50.0f, 0.0f));

	//存在している敵数を１増やす
	CEnemySpawner::Instance()->EnemyAdd();
}

CBoss::~CBoss()
{
	if (mpShield != nullptr)
	{
		//シールドと親子関係を削除する
		mpShield->SetParent(nullptr);
		//シールドの有効フラグをオフにする
		mpShield->SetEnable(false);
	}
	CGameScene::Ui()->Score(10000);
	mClearFrag = true;
	//倒すべき敵の数を１減らす
	//CGameScene::Ui()->EnemyCount(1);
	//存在している敵数を１減らす
	CEnemySpawner::Instance()->EnemyRemove();
	new CEffect(Position(), 50.0f, 50.0f, "Effect\\exp.tga", 4, 4, 8);
}

void CBoss::Update()
{
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	//状態の更新
	/*mpState->Update();

	//状態の切り替え
	if (mState != mpState->State())
	{
		mState = mpState->State();
		switch (mState)
		{
		case EState::EIDLE:
			mpState = mpIdle.get();
			break;
		case EState::EWALK:
			mpState = mpWalk.get();
			break;
		case EState::EATTACK:
			mpState = mpAttack.get();
			break;
			//case EState::EJUMP:
				//mpState = mpJump.get();
				//break;
		default:
			break;

		}
		mpState->Start(this);
	}
	*/

	//GRAVITYの大きさだけ、下方向へ移動させる
	//mPosition = mPosition - CVector(0.0f, GRAVITY, 0.0f);
	//親クラスの更新
	CTransform::Update();
	//カプセルコライダの更新
	mColliderCapsule1.Update();
	mColliderCapsule2.Update();
	mAttackRenge.Update();
	
	//弾のクールタイム
	mBulletCoolTime--;

	//HP処理
	if (mHp <= 0)
	{
		mEnabled = false;
	}

	//技
	
	if (mSkillTime >= SKILL_TIME)
	{
		mSkillTime = 0;
		int random= rand() % 5+1;//1～５の数をランダムに出す
		if (random == 1)
		{
			//追従ミサイルを数発出す
			Missile();
		}
		else if (random == 2)
		{
			//レーザーを出す
			AimLine();
		}
		else if (random == 3)
		{
			//雑魚敵を呼び出す
			CEnemySpawner::Instance()->BossSkillSpawn();
		}
		else if (random == 4)
		{
			//シールドを貼る
			if (mpShield == nullptr)
			{
				//シールドの作成
				mpShield = new CEnemyShield(this,-3,20,20);
			}
		}
		else
		{
			//無し
		}
	}
	//１回目のミサイルが撃たれたことが確認出来たら
	if (mChaseFrag == true)
	{
		//２発目を撃つ準備をする
		mChaseBulletTime++;
	}
	//１秒経ったら
	if (mChaseBulletTime >= 60)
	{
		//２発目を撃つ
		Missile();
	}
	//ボスがダウンしたら
	if (mDownFrag == true)
	{
		//ダウン復帰時間を進める
		mDownTime++;
	}
	//ダウン復帰時間がDOWNTIMEを超えると
	if (mDownTime >= DOWNTIME)
	{
		//ダウンを終了する
		//printf("ダウンが終了");
		mDownTime = 0;
		mDownFrag = false;
		if (mpDown != nullptr)
		{
			mpDown->SetEnable(false);
		}
	}
}

void CBoss::Collision(CCollider* m, CCollider* o)
{
	//状態クラスの衝突処理
	//mpState->Collision(m, o);
	//自身のコライダタイプの判定
	switch (m->Type())
	{


	case CCollider::EType::ECAPSULE://カプセルコライダ


		//相手のタグがエネミーの時
		if (o->Tag() == ETag::EENEMY || o->Tag() == ETag::EENEMYBULLET || o->Tag() == ETag::EATTACKRANGE)
		{
			//衝突しない
			return;
		}
	}
	//相手のコライダがカプセルコライダの時
	if (o->Type() == CCollider::EType::ECAPSULE)
	{

		CVector adjust;//調整用ベクトル


		//カプセルとカプセルの衝突判定
		if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
		{
			/*
			if (m->Tag() != ETag::EATTACKRANGE)
			{
				if (o->Tag() == ETag::EBULLET)
				{
					//printf("敵1に弾が当たった");


				}

			}
			*/



			//相手のタグがプレイヤー範囲かつ自分のタグがエネミーの時
			if (o->Tag() == ETag::EPLAYERRANGE && m->Tag() == ETag::EENEMY)
			{
				//プレイヤーに近すぎるので
				//機体を後方へ移動する
				//mPosition = mPosition + mMatrixRotate.VectorZ() * -VELOCITY * 5;
				//printf("攻撃しない");
				return;
			}
			//相手のタグがプレイヤーかつ自分のタグが索敵範囲の時
			if ((o->Tag() == ETag::EPLAYER && m->Tag() == ETag::EATTACKRANGE))
			{
				//if (o->Tag() == ETag::EBULLET || (o->Tag() == ETag::EPLAYERRANGE)) return;

				//ボスがダウンしていなかったら
				if (mDownFrag == false)
				{
					//printf("攻撃する");
					//printf("索敵範囲に入った");
					
					//索敵範囲内にいるとき技のクールタイムをすすめる
					mSkillTime++;
					//プレイヤーのポインタが0以外の時
					CPlayer* player = CPlayer::Instance();
					//目標地点までのベクトルを求める
					CVector vp = mPoint - mPosition;

					//左ベクトルとの内積を求める
					float dx = vp.Dot(mMatrixRotate.VectorX());
					//上ベクトルとの内積を求める
					float dy = vp.Dot(mMatrixRotate.VectorY());
					//前ベクトルとの内積を求める
					float dz = vp.Dot(mMatrixRotate.VectorZ());
					const float margin = 0.1f;
					//左方向へ回転
					if (dx > margin)
					{
						if (mLaserFrag == false)
						{
							//左へ回転
							mRotation = mRotation + CVector(0.0f, 0.4f, 0.0f);
						}
						//レーザーを撃つときは回転速度を下げる
						else
						{
							//左へ回転
							mRotation = mRotation + CVector(0.0f, 0.2f, 0.0f);
						}

					}
					else if (dx < -margin)
					{
						if (mLaserFrag == false)
						{
							// //右へ回転
							mRotation = mRotation + CVector(0.0f, -0.4f, 0.0f);
						}
						//レーザーを撃つときは回転速度を下げる
						else
						{
							// //右へ回転
							mRotation = mRotation + CVector(0.0f, -0.2f, 0.0f);
						}

					}
					//上下方向へ回転
					if (dy > margin)
					{
						if (mLaserFrag == false)
						{
							//上へ回転
							mRotation = mRotation + CVector(-0.4f, 0.0f, 0.0f);
						}
						//レーザーを撃つときは回転速度を下げる
						else
						{
							//上へ回転
							mRotation = mRotation + CVector(-0.2f, 0.0f, 0.0f);
						}

					}
					else if (dy < -margin)
					{
						if (mLaserFrag == false)
						{
							//下へ回転
							mRotation = mRotation + CVector(0.4f, 0.0f, 0.0f);
						}
						//レーザーを撃つときは回転速度を下げる
						else
						{
							//下へ回転
							mRotation = mRotation + CVector(0.2f, 0.0f, 0.0f);
						}

					}

					//Z軸のずれが50.0以上の時
					if (0.0f < dz && dz > 50.0f)
					{
						//機体前方へ移動する
						mPosition = mPosition + mMatrixRotate.VectorZ() * VELOCITY;
					}

					else if (0.0f < dz && dz < 40.0f)
					{
						mPosition = mPosition + mMatrixRotate.VectorZ() * -VELOCITY * 5;
					}

					//X軸のずれが2.0未満
					if (-4.0f < dx && dx < 4.0f)
					{
						//Y軸のずれが2.0未満
						if (-4.0f < dy && dy < 4.0f)
						{
							//Z軸のずれが40.0未満
							if (0.0f < dz && dz < 60.0f)
							{
								if (mBulletCoolTime <= 0)
								{
									//球を発射します
									
									CEnemyBullet* bullet = new CEnemyBullet(EBulletType::ENORMAL);
									bullet->Set(0.1f, 1.5f);
									bullet->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
									bullet->Rotation(mRotation);
									bullet->Update();
									mBulletCoolTime = BULLET_TIME;
									
									//printf("弾発射");
								}

							}

						}

					}
					CTransform::Update();//行列更新

					//プレイヤーが存在しているとき
					if (player != nullptr)
					{
						//プレイヤーの座標を取得する
						mPoint = player->Position();
					}
					else
					{
						mPoint = mPoint * CMatrix().RotateY(45);
					}


					//プレイヤーを追いかける

				}
				//ボスがダウンしていたら
				else
				{
					if (mpDown==nullptr)
					{
						//ダウンエフェクトを出す
						//printf("エフェクト");
						mpDown = new CDown(this, 10, 0);
					}
				}

			}




		}


	}

	//相手のコライダが三角コライダの時
	if (o->Type() == CCollider::EType::ETRIANGLE)
	{
		CVector adjust;//調整用ベクトル
		//三角形とカプセルの衝突判定
		if (CCollider::CollisionTriangleCapsule(o, m, &adjust))
		{
			//位置の更新
			//現在のワールドでの位置
			mPosition = (CVector() * mMatrix + adjust);
			//前方の位置を求める
			CVector forward = (CVector(0.0f, 0.0f, 1.0f) * mMatrix + adjust);

			if (o->Parent())
			{
				//親のローカル座標へ変換
				mPosition = mPosition * o->Parent()->CombinedMatrix().Inverse();
				//親のローカル座標へ変換
				forward = forward * o->Parent()->CombinedMatrix().Inverse();


			}
			//ローカルの座標の向きを求める
			forward = forward - mPosition;
			//Y軸の回転角度の度数
			//atan2f(forward.X(), forward.Z())* RAD_TO_DEG;
			mRotation = CVector(0.0f, atan2f(forward.X(), forward.Z()) * RAD_TO_DEG, 0.0f);
			//親の設定
			SetParent(o->Parent());
			//行列の更新
			CTransform::Update();
		}
	}
	//break;

}


void CBoss::Collision()
{
	//コライダの優先度変更
	mColliderCapsule1.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mColliderCapsule1, COLLISIONRANGE);

	//コライダの優先度変更
	mColliderCapsule2.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mColliderCapsule2, COLLISIONRANGE);

	//コライダの優先度変更
	mAttackRenge.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mAttackRenge, COLLISIONRANGE);
}

void CBoss::Init(CModelX* model)
{
	//CXCharacter::Init(model);
}

void CBoss::Render()
{
	CCharacter3::Render();
}

void CBoss::EnemyDamage(int hp)
{
	mHp -= hp;
}

void CBoss::Debuff()
{
	//TODO デバフ内容を書く
	printf("Bossがデバフを受けた");
}

void CBoss::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_PATH);
	}
}

//aimを返す
CAimLine* CBoss::GetAimLine(int index)
{
	return aim[index];
}
void CBoss::SetLaserFrag(bool frag)
{
	mLaserFrag = frag;
}
void CBoss::RemoveChild(CTransform* child)
{
	//子供がシールドならば、
	if (child == mpShield)
	{
		//シールドのポインタを空にする
		mpShield = nullptr;
		//シールドが壊れたのでダウンする
		BossDown();
	}
	//子供がダウンエフェクトならば、
	if (child == mpDown)
	{
		//ダウンエフェクトのポインタを空にする
		mpDown = nullptr;
	}
}

void CBoss::BossDown()
{
	mDownFrag = true;
	//printf("ダウン");
}

bool CBoss::GetClearFrag()
{
	if (spBoss != nullptr)
	{
		return mClearFrag;
	}
	
	return false;
}

void CBoss::Missile()
{
	if (mChaseFrag == false)
	{
		//球を発射します
		//1発目
		CEnemyBullet* chasebullet1 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet1->Set(0.1f, 1.5f);
		chasebullet1->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet1->Rotation(mRotation + CVector(-70.0f, 90.0f, 0.0f));
		chasebullet1->Update();
		//２発目
		CEnemyBullet* chasebullet2 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet2->Set(0.1f, 1.5f);
		chasebullet2->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet2->Rotation(mRotation + CVector(-70.0f, -90.0f, 0.0f));
		chasebullet2->Update();
		//３発目
		CEnemyBullet* chasebullet3 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet3->Set(0.1f, 1.5f);
		chasebullet3->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet3->Rotation(mRotation + CVector(-50.0f, 90.0f, 0.0f));
		chasebullet3->Update();
		//４発目
		CEnemyBullet* chasebullet4 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet4->Set(0.1f, 1.5f);
		chasebullet4->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet4->Rotation(mRotation + CVector(-30.0f, -90.0f, 0.0f));
		chasebullet4->Update();
		//フラグをオンにする
		mChaseFrag = true;
	}
	else
	{
		//球を発射します
		//1発目
		CEnemyBullet* chasebullet1 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet1->Set(0.1f, 1.5f);
		chasebullet1->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet1->Rotation(mRotation + CVector(-70.0f, 90.0f, 0.0f));
		chasebullet1->Update();
		//２発目
		CEnemyBullet* chasebullet2 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet2->Set(0.1f, 1.5f);
		chasebullet2->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet2->Rotation(mRotation + CVector(-70.0f, -90.0f, 0.0f));
		chasebullet2->Update();
		//３発目
		CEnemyBullet* chasebullet3 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet3->Set(0.1f, 1.5f);
		chasebullet3->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet3->Rotation(mRotation + CVector(-50.0f, 90.0f, 0.0f));
		chasebullet3->Update();
		//４発目
		CEnemyBullet* chasebullet4 = new CEnemyBullet(EBulletType::ECHASE);
		chasebullet4->Set(0.1f, 1.5f);
		chasebullet4->Position(CVector(0.0f, 0.0f, 2.0f) * mMatrix);
		chasebullet4->Rotation(mRotation + CVector(-30.0f, -90.0f, 0.0f));
		chasebullet4->Update();
		//フラグをオンにする
		mChaseFrag = false;
		mChaseBulletTime = 0;
	}
	
}

//予測線
void CBoss::AimLine()
{
	aim[0]->SetBoolLaser(true);
	aim[1]->SetBoolLaser(true);
	aim[2]->SetBoolLaser(true);
}

void CBoss::Laser()
{
	//1発目
	CEnemyBullet* laserbullet1 = new CEnemyBullet(EBulletType::ELASER);
	laserbullet1->Set(0.1f, 1.5f);
	laserbullet1->Position(CVector(0.0f, 0.0f, 40.0f) * mMatrix);
	laserbullet1->Rotation(mRotation);
	laserbullet1->Update();
	//2発目
	CEnemyBullet* laserbullet2 = new CEnemyBullet(EBulletType::ELASER);
	laserbullet2->Set(0.1f, 1.5f);
	laserbullet2->Position(CVector(6.0f, 0.0f, 50.0f) * mMatrix);
	laserbullet2->Rotation(mRotation + CVector(0.0f, -52.0f, 0.0f));
	laserbullet2->Update();
	//3発目
	CEnemyBullet* laserbullet3 = new CEnemyBullet(EBulletType::ELASER);
	laserbullet3->Set(0.1f, 1.5f);
	laserbullet3->Position(CVector(-6.0f, 0.0f, 50.0f) * mMatrix);
	laserbullet3->Rotation(mRotation + CVector(0.0f, 52.0f, 0.0f));
	laserbullet3->Update();

	//printf("レーザー発射");
}



