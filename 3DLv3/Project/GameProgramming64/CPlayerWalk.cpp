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
	if (CGameScene::Ui()->GetDebbufFrag() == true)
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
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * MoveSpeed()*0.5f);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * MoveSpeed());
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
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * MoveSpeed()*0.5f);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * MoveSpeed());

			}

			//Aキーが押されているときは歩く状態にする
			mState = EState::EWALK;

		}
		else
		{
			//Aキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}
		if (mInput.Key('S'))
		{
			CVector p = mpParent->Position();
			if (mInput.Key(MK_RBUTTON))
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * -MoveSpeed()*0.5);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * -MoveSpeed());
				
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
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * -MoveSpeed()*0.5f);
			}
			else
			{
				mpParent->Position(p + mpParent->MatrixRotate().VectorX() * -MoveSpeed());
			}

			//Dキーが押されているときは歩く状態にする
			mState = EState::EWALK;

			
		}
		else
		{
			//Dキーが押されていないときは待機状態にする
			mState = EState::EIDLE;
		}
		// 左右移動に応じてモデルを傾ける
		mpParent->UpdateModelTilt(mInput.Key('A'), mInput.Key('D'));
	}
	else
	{
		CVector p = mpParent->Position();
		
		mpParent->Position(p + mpParent->MatrixRotate().VectorZ() * VELOCITY*3);
		mpParent->Rotation(mpParent->Rotation() + CVector(0.0f, 0.8f, 0.0f));
		
		mState = EState::EIDLE;
	}
	
}

float CPlayerWalk::MoveSpeed()
{
	//計算式 (基礎移動速度+移動速度スキルのレベル*0.1)*デバフを受けた際のスピード倍率
	//レベルMax時は通常の速度2倍
	return (VELOCITY+ CPlayer::Instance()->GetSkillLevel(ESkillType::EMOVESPEED)*0.2) * mDebuffSpeed;
}
