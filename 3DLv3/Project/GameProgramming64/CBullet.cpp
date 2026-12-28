#include "CBullet.h"
#include "CCollisionManager.h"

#define MODEL_BULLET "res\\cube.obj","res\\cube.mtl"
#define MODEL_DEBUFF_BULLET "res\\Bullet\\DebuffBullet.obj","res\\Bullet\\DebuffBullet.mtl"
#define MODEL_CHASE_BULLET "res\\Bullet\\ChaseBullet.obj","res\\Bullet\\ChaseBullet.mtl"
//静的メンバ変数の定着
CModel CBullet::msModel;
CModel CBullet::msDebuffModel;
CModel CBullet::msChaseModel;

void CBullet::Collision(CCollider* m, CCollider* o)
{
	//コライダのmとoが衝突しているか判定
	//if (CCollider::Collision(m, o))
	//{
		if (o->Tag() == ETag::EBULLET || o->Tag() == ETag::EENEMYBULLET ||o->Tag() == ETag::EPLAYERRANGE)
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
					//弾の種類が追従だったら
					if (BulletType() == EBulletType::ECHASE)
					{
						//爆発エフェクトを出す
						new CEffect(mPosition, 10.0f, 10.0f, "Effect\\exp.tga", 4, 4, 2);
						printf("ミサイルが爆発した");
					}
					if (BulletType()==EBulletType::EDEBUFF)
					{
						o->Parent()->Debuff();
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
					//弾の種類が追従だったら
					if (BulletType() == EBulletType::ECHASE)
					{
						//爆発エフェクトを出す
						new CEffect(mPosition, 10.0f, 10.0f, "Effect\\exp.tga", 4, 4, 2);
						printf("ミサイルが爆発した");
					}
					if (BulletType() == EBulletType::EDEBUFF)
					{
						o->Parent()->Debuff();
					}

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
					//弾の種類が追従だったら
					if (BulletType() == EBulletType::ECHASE)
					{
						//爆発エフェクトを出す
						new CEffect(mPosition, 10.0f, 10.0f, "Effect\\exp.tga", 4, 4, 2);
						printf("ミサイルが爆発した");
					}
					if (BulletType() == EBulletType::EDEBUFF)
					{
						o->Parent()->Debuff();
					}

					mEnabled = false;
				}
			}

			
		}
		
		if (o->Tag() == ETag::EATTACKRANGE)
		{
			if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
			{
				//目標がまだいなかったら
				if (mPointFrag == false)
				{
					printf("目標設定");
					//敵の索敵範囲に入ったらその敵を目標とする
					mPoint = o->Parent()->Position();
					//目標とした敵がいる場合はずっと追いかける
					mPointFrag = true;
				}
			}
			
		}
	//}
}

CBullet::CBullet(EBulletType type)
	: mLife(100)
	, mColliderCapsule1(this, &mMatrix, CVector(0.0f, 1.0f, -1.05f), CVector(0.0f, 1.0f, 1.05f), 0.3f)
{
	if (type == EBulletType::ENORMAL)
	{
		//1～100のランダムな数字を出す
		int r = rand()%100+1;
		//通常の弾が出た時デバフレベル*10%の確率でデバフ弾を出す
		if (CPlayer::Instance()->GetSkillLevel(ESkillType::EDEBUFF) * 10 >= r)
		{
			//デバフの弾のモデルを呼ぶ
			
			//モデルポインタの設定
			mpModel = &msDebuffModel;
			//弾のタイプを設定
			SetBulletType(EBulletType::EDEBUFF);
		}
		//デバフ弾じゃなければ
		else
		{
			//通常の弾のモデルを呼ぶ
			
			//モデルポインタの設定
			mpModel = &msModel;
			//弾のタイプを設定
			SetBulletType(EBulletType::ENORMAL);
		}
		
	}
	if (type == EBulletType::ECHASE)
	{
		//追従弾のモデルを呼ぶ

		//モデルポインタの設定
		mpModel = &msChaseModel;
		//弾のタイプを設定
		SetBulletType(EBulletType::ECHASE);
		//追従弾は生存時間を少し伸ばす
		mLife = mLife * 1.5;
	}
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
void CBullet::Update() 
{
//	CTransform::Update();
	//位置更新　進行方向へ１進む
	//mPosition = mPosition + CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
	//生存時間の判定
	if (mLife-- > 0)
	{
		//目標がいる場合
		if(mPointFrag==true)
		{
			//プレイヤーのホーミングレベルに応じてホーミングする
			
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
				//左へ回転
				mRotation = mRotation + CVector(0.0f, CPlayer::Instance()->GetSkillLevel(ESkillType::EHOMING) * GetBulletMag(), 0.0f);
			}
			else if (dx < -margin)
			{
				// //右へ回転
				mRotation = mRotation + CVector(0.0f, -CPlayer::Instance()->GetSkillLevel(ESkillType::EHOMING) * GetBulletMag(), 0.0f);
			}
			//上下方向へ回転
			if (dy > margin)
			{
				//上へ回転
				mRotation = mRotation + CVector(-CPlayer::Instance()->GetSkillLevel(ESkillType::EHOMING) * GetBulletMag(), 0.0f, 0.0f);
			}
			else if (dy < -margin)
			{
				//下へ回転
				mRotation = mRotation + CVector(CPlayer::Instance()->GetSkillLevel(ESkillType::EHOMING)* GetBulletMag(), 0.0f, 0.0f);
			}
		}

		CTransform::Update();//行列更新

		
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
	if (msDebuffModel.Triangles().empty())
	{
		msDebuffModel.Load(MODEL_DEBUFF_BULLET);
	}
	if (msChaseModel.Triangles().empty())
	{
		msChaseModel.Load(MODEL_CHASE_BULLET);
	}
}

float CBullet::GetBulletMag()
{
	float mag = 0.0f;
	switch (BulletType())
	{
	case EBulletType::ECHASE:
		mag = 0.2f;
		break;
		//追従以外は.0.1にする
	default:
		mag = 0.1f;
	}
	return mag;
}
