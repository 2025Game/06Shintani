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
	mpModel->Render(mMatrix);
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


EState& CCharacter3::State()
{
	return mState;
}