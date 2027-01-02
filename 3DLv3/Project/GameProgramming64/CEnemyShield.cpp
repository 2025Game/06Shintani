#include"CEnemyShield.h"
#include"CXCharacter.h"

//モデルデータの指定
#define MODEL_SHIELD "res\\Shield\\Shield.obj","res\\Shield\\Shield.mtl"
#define MODEL_SHIELDYELLOW "res\\Shield\\ShieldYellow.obj","res\\Shield\\ShieldYellow.mtl"
#define MODEL_SHIELDRED "res\\Shield\\ShieldRed.obj","res\\Shield\\ShieldRed.mtl"
//静的メンバ変数の定着
CModel CEnemyShield::msModel;
CModel CEnemyShield::msModelYellow;
CModel CEnemyShield::msModelRed;

//親とシールドの位置(前)とHpを決める
CEnemyShield::CEnemyShield(CCharacter3* parent, float y,float z,int hp)
	: mHp(hp)
	, mMaxHp(hp)
	, mCollider(this, &mCombinedMatrix, CVector(0.0f,8.0f, 0.0f), 13.0f)
{
	//親のポインタを保存
	SetParent(parent);
	
	
	//モデルポインタの設定
	CCharacter3::mpModel = &msModel;
	mScale = CVector(10.00f, 10.00f, 10.00f);
	mPosition =CVector(0.0f, y, z);
	Tag(ETag::EENEMY);
	mCollider.Tag(ETag::EENEMY);
	//mCollider[0].Tag(ETag::EENEMY);
	//mCollider[1].Tag(ETag::EENEMY);
	//mCollider[2].Tag(ETag::EENEMY);
	//mCollider[3].Tag(ETag::EENEMY);
	//mCollider[4].Tag(ETag::EENEMY);
	//mCollider[5].Tag(ETag::EENEMY);
	//コライダの設定
	//mColliderCapsule1.Tag(ETag::EENEMY);(
	//mCollider[0].Set(this, &mMatrix, CVector(0.8f, 1.5f, 0.4f), CVector(-0.8f, 1.5f, 0.4f), CVector(-0.8f, 0.0f, 0.4f));
	//mCollider[1].Set(this, &mMatrix, CVector(-0.8f, 0.0f, 0.4f), CVector(0.8f, 0.0f, 0.4f), CVector(0.8f, 1.5f, 0.4f));
	//mCollider[2].Set(this, &mMatrix, CVector(1.3f, 1.5f, -0.8f), CVector(0.8f, 1.5f, 0.4f), CVector(0.8f, 0.0f, 0.4f));
	//mCollider[3].Set(this, &mMatrix, CVector(1.3f, 1.5f, -0.8f), CVector(0.8f, 0.0f, 0.4f), CVector(1.3f, 0.0f, -0.8f));
	//mCollider[4].Set(this, &mMatrix, CVector(-0.8f, 1.5f, 0.4f), CVector(-1.3f, 1.5f, -0.8f), CVector(-1.3f, 0.0f, -0.8f));
	//mCollider[5].Set(this, &mMatrix, CVector(-0.8f, 1.5f, 0.4f), CVector(-1.3f, 0.0f, -0.8f), CVector(-0.8f, 0.0f, 0.4f));
}

CEnemyShield::~CEnemyShield()
{
	CTransform* parent = Parent();
	//シールドがなくなるときに、親がいたら親子関係を削除する
	if (parent != nullptr)
	{
		parent->RemoveChild(this);
	}
	CGameScene::Ui()->Score(200);
}



void CEnemyShield::Update()
{
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	//親クラスの更新
	CTransform::Update();

	//何割残っているか判定する
	float rate = (float)mHp / (float)mMaxHp;
	//printf("%f\n", rate);
	//HP処理
	
	if (rate<=0.0)
	{
		//HPがなくなったら消す
		mEnabled = false;
	}
	else if (rate <= 0.3)
	{
		//HPが3割以下の時はシールドの見た目を赤色にする

		if (mpModel != &msModelRed)
		{
			mpModel = &msModelRed;
		}
	}
	else if (rate <= 0.7)
	{
		//HPが７割以下の時はシールドの見た目を黄色にする
	
		if (mpModel != &msModelYellow)
		{
			mpModel = &msModelYellow;
		}
		
	}

	//CTransform::Update();
	
}

void CEnemyShield::Render()
{
	CCharacter3::Render();
}

void CEnemyShield::EnemyDamage(int hp)
{
	CGameScene::Ui()->Score(50);
	mHp -= hp;
}

void CEnemyShield::Collision(CCollider* m, CCollider* o)
{
	if (m->Type() == CCollider::EType::ESPHERE)
	{
		//相手のタグがエネミーの時
		if (o->Tag() == ETag::EENEMY || o->Tag() == ETag::EENEMYBULLET || o->Tag() == ETag::EATTACKRANGE)
		{
			//衝突しない
			return;
		}
	}
	
}

void CEnemyShield::Collision()
{
	//コライダの優先度変更
	//mCollider[0].ChangePriority();
	mCollider.ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[0], COLLISIONRANGE);
	CCollisionManager::Instance()->Collision(&mCollider, COLLISIONRANGE);
	//コライダの優先度変更
	//mCollider[1].ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[1], COLLISIONRANGE);

	//コライダの優先度変更
	//mCollider[2].ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[2], COLLISIONRANGE);

	//コライダの優先度変更
	//mCollider[3].ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[3], COLLISIONRANGE);

	//コライダの優先度変更
	//mCollider[4].ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[4], COLLISIONRANGE);

	//コライダの優先度変更
	//mCollider[5].ChangePriority();
	//衝突処理を実行
	//CCollisionManager::Instance()->Collision(&mCollider[5], COLLISIONRANGE);
	
}

void CEnemyShield::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_SHIELD);
	}
	if (msModelYellow.Triangles().empty())
	{
		msModelYellow.Load(MODEL_SHIELDYELLOW);

	}
	if (msModelRed.Triangles().empty())
	{
		msModelRed.Load(MODEL_SHIELDRED);
	}
}