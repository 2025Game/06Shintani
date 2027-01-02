#include"CShieldItem.h"
//#define GRAVITY 0.0625f//重力
#define ADD_SHIELD 2 //回復量
#define _USE_MATH_DEFINES
#include<math.h>
//ラジアンを度数に変換するための定数
const float RAD_TO_DEG = 180.0f / (float)M_PI;

//モデルデータの指定
#define MODEL_PATH "res\\Item\\ShieldItem\\EnergyCell.obj","res\\Item\\ShieldItem\\EnergyCell.mtl"
//静的メンバ変数の定着
CModel CShieldItem::msModel;

CShieldItem::CShieldItem(const CVector& pos, const CVector& rot, const CVector& scale)
//:mColliderCapsule1(this, &mCombinedMatrix, CVector(0.0f, 2.0f, 5.0f), CVector(0.0f, 3.0f, -8.0f), 2.0f)
	: mCollider(this, &mCombinedMatrix, CVector(0.0f, 0.0f, 0.0f), 10.0f)
{

	//モデルポインタの設定
	CCharacter3::mpModel = &msModel;
	mScale = CVector(2.0f,2.0f, 2.0f);
	//最初は待機状態
	//get()は、unique_ptrが保持しているポインタを取得する関数
	//mpState = mpIdle.get();
	//mpState->Start(this);
	//mState = mpState->State();
	//タグの設定
	Tag(ETag::EITEM);
	//mColliderCapsule1.Tag(ETag::EENEMY);
	mCollider.Tag(ETag::EITEM);
}

CShieldItem::~CShieldItem()
{
	CGameScene::Ui()->Score(500);
	//プレイヤーのシールドを回復する
	CGameScene::Ui()->AddPlayerShield(ADD_SHIELD);
}

void CShieldItem::Update()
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
	//行列の更新
	CTransform::Update();
	//カプセルコライダの更新
	//mColliderCapsule1.Update();

	mRotation = mRotation + CVector(0.0f, 1.0f, 0.0f);
	
}

void CShieldItem::Collision(CCollider* m, CCollider* o)
{
	//状態クラスの衝突処理
	//mpState->Collision(m, o);
	//自身のコライダタイプの判定
	
	


		//相手のタグがエネミーの時
		if (o->Tag() == ETag::EENEMY || o->Tag() == ETag::EENEMYBULLET || o->Tag() == ETag::EATTACKRANGE)
		{
			//衝突しない
			return;
		}
	
	//相手のコライダがカプセルコライダの時
	if (o->Type() == CCollider::EType::ECAPSULE)
	{
		if (o->Tag() == ETag::EPLAYER)
		{
			CVector adjust;//調整用ベクトル


			//カプセルとカプセルの衝突判定
			if (CCollider::Collision(m, o))
			{
				//printf("アイテムに当たった");
				mEnabled = false;
			}
		}
		


	}

	//相手のコライダが三角コライダの時
	if (o->Type() == CCollider::EType::ETRIANGLE)
	{
		if (o->Tag() == ETag::EENEMY)
		{
			return;
		}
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
			//CTransform::Update();
		}
	}
	//break;

}

void CShieldItem::Collision()
{
	//コライダの優先度変更
	//mColliderCapsule1.ChangePriority();
	mCollider.ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mColliderCapsule1, COLLISIONRANGE);
	CCollisionManager::Instance()->Collision(&mCollider, COLLISIONRANGE);
}

void CShieldItem::Init(CModelX* model)
{
	//CXCharacter::Init(model);
}

void CShieldItem::Render()
{
	//CCharacter3::RenderDebug(0.0f, 1.0f, 0.0f);
	CCharacter3::Render();
}

void CShieldItem::EnemyDamage(int hp)
{
}

void CShieldItem::Debuff()
{
}

void CShieldItem::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_PATH);
	}
}



