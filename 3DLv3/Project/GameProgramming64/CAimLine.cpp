#include "CAimLine.h"
#include "CCollisionManager.h"

#define MODEL_BULLET "res\\Bullet\\AimLine.obj","res\\Bullet\\AimLine.mtl"
#define BULLETHP 300 //弾の生存時間
#define VELOCITY 0.2f
//静的メンバ変数の定着
CModel CAimLine::msModel;


CAimLine::CAimLine(CCharacter3* parent)
	: mLife(BULLETHP)
	, mChaseTime(0)
	, mBlinkTimer(0)
{
	//親のポインタを保存
	SetParent(parent);
	//モデルポインタの設定
	mpModel = &msModel;
	
	//スケール設定
	mScale = CVector(1.0f, 1.0f, 50.0f);
	Tag(ETag::ENOME);
}

CAimLine::~CAimLine()
{

}


//更新
void CAimLine::Update()
{
	if (CPlayer::Instance()->GetStopFrag()==true)
	{
		return;
	}
	//親クラスの更新
	CTransform::Update();
	//位置更新　進行方向へ１進む
	//mPosition = mPosition + CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
	//生存時間の判定
	if (mLife-- > 0) {
		//CTransform::Update();
		//位置更新
		//mPosition = mPosition + mMatrixRotate.VectorZ() * VELOCITY;
	}
	else
	{
		//無効にする
		//mEnabled = false;
	}
	//ボスがレーザーを出そうとしたら
	if (mLaserFrag == true)
	{
		//タイマーを進める
		mBlinkTimer++;
	}

	//タイマーが5秒に達したら
	if (mBlinkTimer >= 300)
	{
		//ビームを撃つことを親（ボス）に知らせ、予測線を非表示にする
		//ビームを一回だけ撃たせたいので配列１だけ通す
		if (this==CBoss::Instance()->GetAimLine(0))
		{
			CBoss::Instance()->Laser();
			CBoss::Instance()->SetLaserFrag(false);
		}
		mBlinkTimer = 0;
		mVisibleFrag = true;
		mLaserFrag = false;
	}
	//タイマーが3秒に達したら
	else if (mBlinkTimer >= 180)
	{
		//10f毎に予測線を点滅させる
		if (mBlinkTimer % 10 == 0)
		{
			mVisibleFrag = !mVisibleFrag;
			CBoss::Instance()->SetLaserFrag(true);
		}
	}
	//タイマーが3秒立つ前は
	else if(mBlinkTimer>=1)
	{
		//30f毎に予測線を点滅させる
		if (mBlinkTimer % 30 == 0)
		{
			mVisibleFrag = !mVisibleFrag;
		}
	}
	
}

//描画

void CAimLine::Render()
{
	if (mVisibleFrag==true)
	{
		return;
	}

	mpModel->Render(mMatrix);
}


void CAimLine::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_BULLET);
	}
	
}

void CAimLine::SetBoolLaser(bool frag)
{
	mLaserFrag = frag;
}
