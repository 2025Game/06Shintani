#include "CBullet.h"
#include "CCollisionManager.h"

#define MODEL_BULLET "res\\cube.obj","res\\cube.mtl"

//静的メンバ変数の定着
CModel CBullet::msModel;

void CBullet::Collision(CCollider* m, CCollider* o)
{
	//コライダのmとoが衝突しているか判定
	//if (CCollider::Collision(m, o))
	//{
		if (o->Tag() == ETag::EBULLET || o->Tag() == ETag::EENEMYBULLET || o->Tag() == ETag::EATTACKRANGE || o->Tag() == ETag::EPLAYERRANGE)
		{
			//相手のタグがEBULLETの時は衝突処理を行わない
			return;
		}
		
		CVector adjust;//調整用ベクトル
		if (o->Tag() == ETag::EENEMY)
		{
			if (o->Type() == CCollider::EType::ECAPSULE)
			{
				//カプセルとカプセルの衝突判定
				if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
				{
					//敵と衝突している時は無効にする
					printf("弾が当たった");
					CGameScene::Ui()->Score(100);
					CPlayer::Instance()->Combo();
					o->Parent()->EnemyDamage(1);
					if (o->Parent()->Tag() == ETag::EBOSS)
					{
						CGameScene::Ui()->HpDamage(EHpType::BOSS_HP, 1);
					}

					mEnabled = false;
				}
			}
			if (o->Type() == CCollider::EType::ETRIANGLE)
			{
				if (CCollider::CollisionTriangleCapsule(o, m, &adjust))
				{
					//敵と衝突している時は無効にする
					printf("弾が当たった");
					CGameScene::Ui()->Score(50);
					CPlayer::Instance()->Combo();
					o->Parent()->EnemyDamage(1);
					mEnabled = false;
				}
			}
			if (o->Type() == CCollider::EType::ESPHERE)
			{
				if (CCollider::Collision(m, o))
				{
					printf("弾が当たった");
					CGameScene::Ui()->Score(100);
					CPlayer::Instance()->Combo();
					o->Parent()->EnemyDamage(1);
					if (o->Parent()->Tag() == ETag::EBOSS)
					{
						CGameScene::Ui()->HpDamage(EHpType::BOSS_HP, 1);
					}

					mEnabled = false;
				}
			}

			
		}
		
		
	//}
}

CBullet::CBullet()
	: mLife(100)
	, mColliderCapsule1(this, &mMatrix, CVector(0.0f, 1.0f, -1.05f), CVector(0.0f, 1.0f, 1.05f), 0.3f)
{
	
	//モデルポインタの設定
	mpModel = &msModel;
	Tag(ETag::EBULLET);
	mColliderCapsule1.Tag(ETag::EBULLET);
}


//幅と奥行きの設定
//Set(幅, 奥行)
void CBullet::Set(float w, float d) {
	//スケール設定
	mScale = CVector(0.2f, 0.2f, 1.0f);
	//三角形の頂点設定
	mT.Vertex(CVector(w, 0.0f, 0.0f), CVector(0.0f, 0.0f, -d), CVector(-w, 0.0f, 0.0f));
	//三角形の法線設定
	mT.Normal(CVector(0.0f, 1.0f, 0.0f));
}

//更新
void CBullet::Update() {
//	CTransform::Update();
	//位置更新　進行方向へ１進む
	//mPosition = mPosition + CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
	//生存時間の判定
	if (mLife-- > 0) {
		CTransform::Update();
		//位置更新
		mPosition = mPosition + CVector(0.0f, 0.0f, 0.5f) * mMatrixRotate;;
		mColliderCapsule1.Update();
	}
	else 
	{
		//無効にする
		mEnabled = false;
	}
}

//描画
/*
void CBullet::Render() 
{
	
	//DIFFUSE黄色設定
	float c[] = { 1.0f, 1.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, c);
	//三角形描画
	mT.Render(mMatrix);
	//mCollider.Render();
}
*/
void CBullet::Collision()
{
	//コライダの優先度変更
	mColliderCapsule1.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mColliderCapsule1, COLLISIONRANGE);
}
void CBullet::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_BULLET);
	}
}