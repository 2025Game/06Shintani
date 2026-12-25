#include "CCharacter3.h"
#include "CApplication.h"

CCharacter3::CCharacter3(int priority)
	:mpModel(nullptr)
{
	mPriority = priority;
	CTaskManager::Instance()->Add(this);
}

CCharacter3::CCharacter3()
	:mpModel(nullptr)
{
	//タスクリストに追加
	CTaskManager::Instance()->Add(this);
}


CCharacter3::~CCharacter3()
{
	//タスクリストから削除
	CTaskManager::Instance()->Remove(this);
}

void CCharacter3::Model(CModel* m)
{
	mpModel = m;
}

//描画処理
void CCharacter3::Render()
{
	// 描画用の行列を作成
    CMatrix renderMatrix = mMatrix;

    // モデルの見た目だけZ軸回転
    CMatrix tiltMatrix;

    tiltMatrix.RotateZ(mModelTilt);

    // 描画用行列に傾きを反映
    renderMatrix = tiltMatrix * renderMatrix;

    // 描画
    mpModel->Render(renderMatrix);
}

void CCharacter3::RenderDebug(float r, float g, float b)
{
	glPushMatrix();
	//コライダの中心座標を計算
	//自分の座標×親の変換行列を掛ける
	CVector pos = Position();
	//中心座標へ移動
	glMultMatrixf(CMatrix().Translate(pos.X(), pos.Y(), pos.Z()).M());
	//DIFFUSE赤色設定
	float c[] = { r, g, b, 1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, c);
	glutSolidCube(mScale.X() * 5.0f);
	glPopMatrix();
}

void CCharacter3::UpdateModelTilt(bool left, bool right)
{
	float targetTilt = 0.0f;

	// 左移動
	if (left && !right)
	{
		targetTilt = -25.0f;
	}
	// 右移動
	else if (right && !left)
	{
		targetTilt = 25.0f;
	}

	// 滑らかに傾ける
	mModelTilt += (targetTilt - mModelTilt) * 0.1f;
}


EState& CCharacter3::State()
{
	return mState;
}