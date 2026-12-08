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
	

	Tag(ETag::EENEMYBULLET);
}

CAimLine::~CAimLine()
{

}


//幅と奥行きの設定
//Set(幅, 奥行)
void CAimLine::Set(float w, float d) {
	//スケール設定
	mScale = CVector(1.0f, 1.0f, 50.0f);
	//三角形の頂点設定
	mT.Vertex(CVector(w, 0.0f, 0.0f), CVector(0.0f, 0.0f, -d), CVector(-w, 0.0f, 0.0f));
	//三角形の法線設定
	mT.Normal(CVector(0.0f, 1.0f, 0.0f));
}

//更新
void CAimLine::Update()
{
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
	mBlinkTimer++;
	if (mBlinkTimer >= 180)
	{
		if (mBlinkTimer % 10 == 0)
		{
			mVisible = !mVisible;
		}
	}
	else
	{
		if (mBlinkTimer % 30 == 0)
		{
			mVisible = !mVisible;
		}
	}
	
}

//描画

void CAimLine::Render()
{
	if (!mVisible)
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