#include "CPlayerWalk.h"
#include"CXCharacter.h"
#include"CCamera.h"

//移動速度
#define VELOCITY 0.4f
//回転速度
#define ROTATIONSPEED 2.0f

void CPlayerWalk::Start(CCharacter3* parent)
{
	//親のポインタを保存
	mpParent = parent;
	//アニメーションの変更
	//mpParent->ChangeAnimation(1, true, 60);
	mState = EState::EWALK;//状態の種類を歩くにする
}

void CPlayerWalk::Update()
{
	//プレイヤーがデバフを受けていたら
	if (CGameScene::Ui()->DebbufFrag() == true)
	{
		//移動速度を低下させる
		mDebuffSpeed = 0.5f;
	}
	else
	{
		mDebuffSpeed = 1.0f;
	}
	//カメラの右方向ベクトルを取得する
	CVector cx;
	//カメラの右方向ベクトルを取得する
	CVector cy;
	//進行すべき前方向のベクトルを取得する
	CVector cz;

	cx = CCamera::Instance()->ModelViewInverse().VectorX();
	cy = CCamera::Instance()->ModelViewInverse().VectorY();
	cz = CCamera::Instance()->ModelViewInverse().VectorZ() * -1;

	
	//プレイヤーの前方向ベクトルを取得する
	CVector fwd = mpParent->CombinedMatrix().VectorZ();
	//内積を計算して、回転量（１０度以内）を求める
	float dx = cx.Dot(fwd);
	float dy = cy.Dot(fwd);
	float dz = cz.Dot(fwd);
	if (abs(dx) < 0.01f)
	{
		if (dz < 0.0f)
		{
			dx = 1.0f;
		}
	}
	CVector rot(dy * 10.0f,dx*10.0f,0.0f);
	
	//クリアしてから4秒立っていなければ移動できる
	if (CGameScene::Ui()->GetClearTime() <= 240)
	{
		//プレイヤーをカメラ方向へ回転させる
		mpParent->Rotation(mpParent->Rotation() + rot);


		//カメラを逆回転させる
		CCamera::Instance()->Rotation(CCamera::Instance()->Rotation() - rot);
		if (mInput.Key('W'))
		{
			CVector p = mpParent->Position();
			if (mInput.Key(MK_RBUTTON))
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * VELOCITY * 0.5 * mDebuffSpeed);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * VELOCITY * mDebuffSpeed);
			}

			//Wキーが押されているときは歩く状態にする
			mState = EState::EWALK;

		}
		else
		{
			//Wキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}

		if (mInput.Key('A'))
		{
			CVector p = mpParent->Position();
			if (mInput.Key(MK_RBUTTON))
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * VELOCITY * 0.5 * mDebuffSpeed);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * VELOCITY * mDebuffSpeed);
				if (mpParent->Rotation().Z() >= -25.0)
				{
					mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.0f, -1.0f));
				}
				
			}

			//Aキーが押されているときは歩く状態にする
			mState = EState::EWALK;

		}
		else
		{
			if (mpParent->Rotation().Z() <= 0)
			{
				mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.0f, 1.0f));
			}
			//Aキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}
		if (mInput.Key('S'))
		{
			CVector p = mpParent->Position();
			if (mInput.Key(MK_RBUTTON))
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * -VELOCITY * 0.5 * mDebuffSpeed);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * -VELOCITY * mDebuffSpeed);
				
			}

			//Sキーが押されているときは歩く状態にする
			mState = EState::EWALK;


		}
		else
		{
			//Sキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}
		if (mInput.Key('D'))
		{
			CVector p = mpParent->Position();
			if (mInput.Key(MK_RBUTTON))
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * -VELOCITY * 0.5 * mDebuffSpeed);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * -VELOCITY * mDebuffSpeed);
				
				if (mpParent->Rotation().Z() <= 25.0)
				{
					mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.0, 1.0f));
				}
			}

			//Dキーが押されているときは歩く状態にする
			mState = EState::EWALK;


		}
		else
		{
			if (mpParent->Rotation().Z() >= 0.0)
			{
				mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.0, -1.0f));
			}
			//Dキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}
	}
	else
	{
		CVector p = mpParent->Position();
		
		mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * VELOCITY*3);
		mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.8f, 0.0f));
		
		mState = EState::EIDLE;
	}
	
}
