#include "CEnemyBullet.h"
#include "CCollisionManager.h"

#define MODEL_BULLET "res\\Bullet\\EnemyBullet.obj","res\\Bullet\\EnemyBullet.mtl"
#define MODEL_DEBUFF_BULLET "res\\Bullet\\EnemyDebuffBullet.obj","res\\Bullet\\EnemyDebuffBullet.mtl"
#define MODEL_CHASE_BULLET "res\\Bullet\\EnemyChaseBullet.obj","res\\Bullet\\EnemyChaseBullet.mtl"
#define MODEL_LASER_BULLET "res\\Bullet\\EnemyLaser.obj","res\\Bullet\\EnemyLaser.mtl"

#define BULLETHP 300 //弾の生存時間
#define VELOCITY 0.2f
//静的メンバ変数の定着
CModel CEnemyBullet::msModel;
CModel CEnemyBullet::msDebuffModel;
CModel CEnemyBullet::msChaseModel;
CModel CEnemyBullet::msLaserModel;

void CEnemyBullet::Collision(CCollider* m, CCollider* o)
{
	//コライダのmとoが衝突しているか判定
	//if (CCollider::Collision(m, o))
	//{
	if (o->Tag() == ETag::EBULLET || o->Tag() == ETag::EENEMYBULLET ||o->Tag() == ETag::EATTACKRANGE|| o->Tag() == ETag::EPLAYERRANGE )
	{
		//相手のタグがEBULLETの時は衝突処理を行わない
		return;
	}

	CVector adjust;//調整用ベクトル
	if (o->Tag() == ETag::EPLAYER)
	{
		//カプセルとカプセルの衝突判定
		if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
		{
			//プレイヤーと衝突している時は無効にする
			
			//デバフ処理
			if (m->Parent()->BulletType() == EBulletType::EDEBUFF)
			{
				//printf("デバフを与えた");
				o->Parent()->Debuff();
			}
			// //ダメージ処理
			if (CGameScene::Ui()->GetShield() <= 0)
			{
				//残っているシールドが０以下だったらHPを減らす
				CGameScene::Ui()->HpDamage(EHpType::PLAYER_HP,1);
			}
			else
			{
				//シールドが残っている場合はシールドを減らす
				CGameScene::Ui()->ShieldDamage(1);
			}
			
			mEnabled = false;
		}
	}

}

CEnemyBullet::CEnemyBullet(EBulletType type)
	: mLife(BULLETHP)
	, mChaseTime(0)
	, mColliderCapsule1(this, &mMatrix, CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 0.01f), 0.5f)
{
	//指定した相手がこのタイプだったら
	if (type == EBulletType::ENORMAL)
	{
		//通常の弾のモデルを呼ぶ
		
		//モデルポインタの設定
		mpModel = &msModel;
		//弾のタイプを設定
		SetBulletType(EBulletType::ENORMAL);
	}
	if (type == EBulletType::EDEBUFF)
	{
		//デバフの弾のモデルを呼ぶ
		
		//モデルポインタの設定
		mpModel = &msDebuffModel;
		//弾のタイプを設定
		SetBulletType(EBulletType::EDEBUFF);
	}
	if (type == EBulletType::ECHASE)
	{
		//追従弾のモデルを呼ぶ

		//モデルポインタの設定
		mpModel = &msChaseModel;
		//弾のタイプを設定
		SetBulletType(EBulletType::ECHASE);
		//追従弾は生存時間を少し伸ばす
		mLife = BULLETHP*1.5;
	}
	if (type == EBulletType::ELASER)
	{
		//デバフの弾のモデルを呼ぶ

		//モデルポインタの設定
		mpModel = &msLaserModel;
		//弾のタイプを設定
		SetBulletType(EBulletType::ELASER);
	}
	Tag(ETag::EENEMYBULLET);
	mColliderCapsule1.Tag(ETag::EENEMYBULLET);
}


//幅と奥行きの設定
//Set(幅, 奥行)
void CEnemyBullet::Set(float w, float d) 
{
	//スケール設定
	if (BulletType() == EBulletType::ELASER)
	{
		mScale = CVector(0.5f, 0.5f, 20.0f);
	}
	else
	{
		mScale = CVector(0.5f, 0.5f, 0.5f);
	}
	
	//三角形の頂点設定
	mT.Vertex(CVector(w, 0.0f, 0.0f), CVector(0.0f, 0.0f, -d), CVector(-w, 0.0f, 0.0f));
	//三角形の法線設定
	mT.Normal(CVector(0.0f, 1.0f, 0.0f));
}

//更新
void CEnemyBullet::Update() 
{
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	//	CTransform::Update();
		//位置更新　進行方向へ１進む
		//mPosition = mPosition + CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
		//生存時間の判定
	if (mLife-- > 0) 
	{
		CTransform::Update();
		if (BulletType() == EBulletType::ELASER)
		{
			//位置更新
			mPosition = mPosition + mMatrixRotate.VectorZ() * VELOCITY*20;
		}
		else
		{
			//位置更新
			mPosition = mPosition + mMatrixRotate.VectorZ() * VELOCITY;
		}
		
		mColliderCapsule1.Update();
	}
	else 
	{
		//無効にする
		mEnabled = false;
	}

	if (BulletType() == EBulletType::ECHASE)
	{
		mChaseTime++;
		//１秒経ったら追従し始める
		if (mChaseTime >= 60)
		{
			//４秒経ったら追従をやめる
			if (mChaseTime <= 240)
			{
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
					//左へ回転
					mRotation = mRotation + CVector(0.0f, 2.0f, 0.0f);
				}
				else if (dx < -margin)
				{
					// //右へ回転
					mRotation = mRotation + CVector(0.0f, -2.0f, 0.0f);
				}
				//上下方向へ回転
				if (dy > margin)
				{
					//上へ回転
					mRotation = mRotation + CVector(-2.0f, 0.0f, 0.0f);
				}
				else if (dy < -margin)
				{
					//下へ回転
					mRotation = mRotation + CVector(2.0f, 0.0f, 0.0f);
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
			
		}
		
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
void CEnemyBullet::Collision()
{
	//コライダの優先度変更
	mColliderCapsule1.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mColliderCapsule1, COLLISIONRANGE);
}

void CEnemyBullet::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_BULLET);
	}
	//モデルデータがなければ読み込み
	if (msDebuffModel.Triangles().empty())
	{
		msDebuffModel.Load(MODEL_DEBUFF_BULLET);
	}
	//モデルデータがなければ読み込み
	if (msChaseModel.Triangles().empty())
	{
		msChaseModel.Load(MODEL_CHASE_BULLET);
	}
	//モデルデータがなければ読み込み
	if (msLaserModel.Triangles().empty())
	{
		msLaserModel.Load(MODEL_LASER_BULLET);
	}
}