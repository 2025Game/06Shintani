#include"CPlayer.h"
//#define GRAVITY 0.0625f//重力
#define _USE_MATH_DEFINES
#include<math.h>
#include"CCamera.h"
//ラジアンを度数に変換するための定数
const float RAD_TO_DEG = 180.0f / (float)M_PI;

//モデルデータの指定
#define MODEL_PATH "res\\Spaceship\\SpaceShip.obj","res\\Spaceship\\SpaceShip.mtl"
//静的メンバ変数の定着
CModel CPlayer::msModel;
// 最大HP
#define MAX_HP 5
//#define MAX_SHIELD 5
#define MAX_CHASEBULLET_TIME 900//ミサイルを発射するまでの間隔
//止める最大時間
#define MAX_STOP_TIMER 120.0f
CPlayer* CPlayer::spInstance = nullptr;

CPlayer::CPlayer()
	:mColliderCapsule1(this, &mMatrix, CVector(0.0f, 0.0f, 20.0f), CVector(0.0f, 0.0f, -20.0f), 1.1f)
	//, mColliderCapsule2(this, &mMatrix, CVector(2.0f, -1.0f, 20.0f), CVector(4.5f, -2.0f, 0.0f), 0.4f)
	//, mColliderCapsule3(this, &mMatrix, CVector(-2.0f, -1.0f, 20.0f), CVector(-4.5f, -2.0f, 0.0f), 0.4f)
	, mPlayerRenge(this, &mMatrix, CVector(-2.0f, -1.0f, 20.0f), CVector(-4.5f, -2.0f, 0.0f), 20.0f)
	, mCombo(0)
	, mHomingLevel(0)
	, mShieldLevel(0)
	, mMissileLevel(0)
	, mMoveSpeedLevel(0)
	, mDebuffLevel(0)
	, mChaseBulletTime(MAX_CHASEBULLET_TIME)
	, mTimeStopTimer(0)
{
	
	//モデルポインタの設定
	CCharacter3::mpModel = &msModel;
	mScale = CVector(0.20f, 0.20f, 0.20f);

	mPosition = mPosition + CVector(1.0f, 0.0f, 0.0f);
	//待機状態の作成
	mpIdle = std::make_unique<CPlayerIdle>();
	//最初は待機状態
	//get()は、unique_ptrが保持しているポインタを取得する関数
	mpState = mpIdle.get();
	mpState->Start(this);
	mState = mpState->State();
	//歩く状態の作成
	mpWalk = std::make_unique<CPlayerWalk>();
	//攻撃状態の作成
	//mpAttack = std::make_unique<CPlayerAttack>();
	//ジャンプ状態の作成
	//mpJump = std::make_unique<CPlayerJump>();
	//カメラの親をプレイヤーにする
	CCamera::Instance()->SetParent(this);
	//タグの設定
	Tag(ETag::EPLAYER);
	mColliderCapsule1.Tag(ETag::EPLAYER);
	//mColliderCapsule2.Tag(ETag::EPLAYER);
	//mColliderCapsule3.Tag(ETag::EPLAYER);
	mPlayerRenge.Tag(ETag::EPLAYERRANGE);
	//インスタンスの設定
	spInstance = this;
	//マウスを非表示にする
	mInput.MouseShowCursor(false);
	CGameScene::Ui()->SetHp(EHpType::PLAYER_HP,MAX_HP);
	//レベルに応じてシールドの残量も増えていく
	CGameScene::Ui()->SetPlayerShield(0);
	//止めれる最大時間を設定する
	mTimeStopTimer = MAX_STOP_TIMER;
}

void CPlayer::Update()
{
	//状態の更新
	mpState->Update();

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

	//GRAVITYの大きさだけ、下方向へ移動させる
	//mPosition = mPosition - CVector(0.0f, GRAVITY, 0.0f);
	//親クラスの更新
	CTransform::Update();
	//カメラの位置をプレイヤーの少し上にする
	CCamera::Instance()->Position(CVector(0.0f, 4.0f, 0.0f));
	//カプセルコライダの更新
	mColliderCapsule1.Update();
	//mColliderCapsule2.Update();
	//mColliderCapsule3.Update();
	mPlayerRenge.Update();

	//クリアしてから4秒立っていなければ弾を撃てれる
	if (CGameScene::Ui()->GetClearTime() <= 240)
	{
		//左クリックで弾発射
		if (mInput.Key(VK_LBUTTON))
		{
			if (mBulletCoolTime <= 0)
			{
				if (mBulletFlag == false)
				{
					CBullet* bullet = new CBullet(EBulletType::ENORMAL);
					bullet->Set(0.1f, 1.5f);
					bullet->Position(CVector(1.5f, -3.0f, 35.0f) * mMatrix);
					bullet->Rotation(mRotation);
					bullet->Update();
					mBulletFlag = true;
					mBulletCoolTime = 20;
				}
				else if (mBulletFlag == true)
				{
					CBullet* bullet = new CBullet(EBulletType::ENORMAL);
					bullet->Set(0.1f, 1.5f);
					bullet->Position(CVector(-1.5f, -3.0f, 35.0f) * mMatrix);
					bullet->Rotation(mRotation);
					bullet->Update();
					mBulletFlag = false;
					mBulletCoolTime = 20;
				}

				//CApplication::TaskManager()->Add(bullet);
			}

		}
		if (mChaseBulletTime >= 0)
		{
			//ミサイルの発射時間をミサイルスキルレベル×1減らす
			//初期状態はスキルレベルが０なので減らない
			mChaseBulletTime = mChaseBulletTime - GetSkillLevel(ESkillType::EMISSILE);
		}
		//発射時間が0になるとミサイルを撃つ
		else
		{
			CBullet* bullet = new CBullet(EBulletType::ECHASE);
			bullet->Set(0.1f, 1.5f);
			bullet->Position(CVector(0.0f, -3.0f, 35.0f) * mMatrix);
			bullet->Rotation(mRotation);
			bullet->Update();
			mChaseBulletTime = MAX_CHASEBULLET_TIME;
		}
	}
	//４秒立っていたら
	else
	{
		if (Rotation().X() != 0.0f)
		{
			Rotation(CVector(0.0f, 0.0f, 0.0f));
			//printf("0じゃない");
			CCamera::Instance()->Rotation(CCamera::Instance()->Rotation() + CVector(20.0, 0.0f, 0.0f));
		}
		else
		{
			//クリア用のカメラ視点にする
			CCamera::Instance()->Position(CVector(2.0f, 0.0f, -2.0f));

		}

	}

	/*
	else
	{
		//撃ってなかったらクールタイムをなくす
		BulletCoolTime = 0;
	}
	*/
	//弾のクールタイム
	mBulletCoolTime--;

	//UI設定
	CGameScene::Ui()->PosX(mPosition.X());
	CGameScene::Ui()->PosY(mPosition.Y());
	CGameScene::Ui()->PosZ(mPosition.Z());

	//時間を止める

	if (mInput.Key('E'))
	{
		if (!isPushStopTimer)
		{
			isPushStopTimer = true;

			//時間停止していない場合
			if (!mTimeStop && mTimeStopTimer > 0)
			{
				mTimeStop = true;
				printf("時間を止める");
			}
		}
	}
	else
	{
		isPushStopTimer = false;
	}

	//時間停止中
	if (mTimeStop)
	{
		mTimeStopTimer--;

		if (mTimeStopTimer <= 0)
		{
			mTimeStopTimer = 0;
			mTimeStop = false;

			printf("時間停止終了");
		}
	}
	// 時間停止していない場合
	else
	{
		//最大値まで回復
		if (mTimeStopTimer < MAX_STOP_TIMER)
		{
			mTimeStopTimer++;
		}
	}
}


void CPlayer::Collision(CCollider* m, CCollider* o)
{
	if (o == &mColliderCapsule1 || o == &mPlayerRenge)// o == &mColliderCapsule2 || o == &mColliderCapsule3 ||
	{
		//相手がプレイヤーのコライダの時は衝突処理を行わない

		return;
	}
	if (o->Tag() == ETag::EBULLET || o->Tag() == ETag::EATTACKRANGE || o->Tag() == ETag::EPLAYERRANGE)
	{
		//相手が自分の弾または相手の索敵範囲または自分の範囲だった場合は衝突処理を行わない
		return;
	}
	if (m->Tag() == ETag::EPLAYERRANGE && o->Tag() == ETag::EENEMY)
	{
		//自分の範囲と敵は衝突処理を行わない
		return;
	}
	if (o->Tag() == ETag::EENEMYBULLET)
	{
		//弾とは衝突処理を行わない
		return;
	}
	//状態クラスの衝突処理
	mpState->Collision(m, o);
	//自身のコライダタイプの判定
	switch (m->Type())
	{
		/*case CCollider::EType::ELINE://線分コライダ
			//相手のコライダが三角コライダの時
			if (o->Type() == CCollider::EType::ETRIANGLE)
			{
				CVector adjust;//調整用ベクトル
				//三角形と線分の衝突判定
				if (CCollider::CollisionTriangleLine(o, m, &adjust))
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
					mRotation =CVector(0.0f, atan2f(forward.X(), forward.Z()) * RAD_TO_DEG, 0.0f);
					//親の設定
					mpParent = o->Parent();
					//行列の更新
					CTransform::Update();
				}
			}
			break;*/
	case CCollider::EType::ECAPSULE://カプセルコライダ



		//相手のコライダがカプセルコライダの時
		if (o->Type() == CCollider::EType::ECAPSULE)
		{

			//printf("%d",o->Tag());
			CVector adjust;//調整用ベクトル
			//カプセルとカプセルの衝突判定
			if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
			{
				

				//衝突している場合、プレイヤーの位置を調整する
				mPosition = CVector() * mMatrix + adjust;
				//親子関係がある場合
				if (m->Parent() && m->Parent()->Parent())
				{
					//親のローカル座標へ変換
					mPosition = mPosition * m->Parent()->Parent()->CombinedMatrix().Inverse();
				}
				//行列の更新
				CTransform::Update();
				//printf("%d", o->Tag());
				//printf("当たった");

			}
		}

		//相手のコライダが三角コライダの時
		if (o->Type() == CCollider::EType::ETRIANGLE)
		{
			CVector adjust;//調整用ベクトル
			//三角形とカプセルの衝突判定
			if (CCollider::CollisionTriangleCapsule(o, m, &adjust))
			{
				//相手がエネミーだと衝突しない
				if (o->Tag() == ETag::EENEMY)
				{
					return;
				}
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
}

void CPlayer::Collision()
{
	//コライダの優先度変更
	mColliderCapsule1.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mColliderCapsule1, COLLISIONRANGE);
	//コライダの優先度変更
	//mColliderCapsule2.ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mColliderCapsule2, COLLISIONRANGE);
	//コライダの優先度変更
	//mColliderCapsule3.ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mColliderCapsule3, COLLISIONRANGE);
	//コライダの優先度変更
	mPlayerRenge.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mPlayerRenge, COLLISIONRANGE);
}

void CPlayer::Init(CModelX* model)
{
	//CXCharacter::Init(model);
}

void CPlayer::Render()
{
	CCharacter3::Render();
}



CPlayer* CPlayer::Instance()
{
	return spInstance;
}

void CPlayer::Debuff()
{
	printf("プレイヤーがデバフを受けた");
	CGameScene::Ui()->DebuffFrag(true);
}
void CPlayer::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_PATH);
	}
}

void CPlayer::Combo()
{
	//コンボを１増やす
	mCombo++;
}

int CPlayer::GetCombo()
{
	return mCombo;
}

void CPlayer::ComboReset()
{
	printf("コンボが途切れた");
	mCombo = 0;
}

void CPlayer::AddSkillLevel(ESkillType type)
{
	//指定したスキルレベルを上げる
	
	switch (type)
	{
	case ESkillType::EHOMING:
		//レベルが５以上じゃなかったら
		if (mHomingLevel <= 5)
		{
			mHomingLevel++;
		}
		break;
	case ESkillType::ESHIELD:
		//レベルが５以上じゃなかったら
		if (mShieldLevel <= 5)
		{
			mShieldLevel++;
		}
		break;
	case ESkillType::EMISSILE:
		//レベルが５以上じゃなかったら
		if (mMissileLevel <= 5)
		{
			mMissileLevel++;
		}
		break;
	case ESkillType::EMOVESPEED:
		//レベルが５以上じゃなかったら
		if (mMoveSpeedLevel <= 5)
		{
			mMoveSpeedLevel++;
		}
		break;
	case ESkillType::EDEBUFF:
		//レベルが５以上じゃなかったら
		if (mDebuffLevel <= 5)
		{
			mDebuffLevel++;
		}
		break;
	}
	
}

int CPlayer::GetSkillLevel(ESkillType type)
{
	//現在のスキルレベルを返す
	int level = 0;
	switch (type)
	{
	case ESkillType::EHOMING:
		level = mHomingLevel;
		break;
	case ESkillType::ESHIELD:
		level = mShieldLevel;
		break;
	case ESkillType::EMISSILE:
		level = mMissileLevel;
		break;
	case ESkillType::EMOVESPEED:
		level = mMoveSpeedLevel;
		break;
	case ESkillType::EDEBUFF:
		level = mDebuffLevel;
		break;
	}
	return level;
}

bool CPlayer::GetStopFrag()
{
	return mTimeStop;
}
