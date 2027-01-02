#include"CDown.h"
#include"CXCharacter.h"

//モデルデータの指定
#define MODEL_EFFECT "res\\Effect\\Down.obj","res\\Effect\\Down.mtl"
//静的メンバ変数の定着
CModel CDown::msModel;

//親とエフェクトの位置(前)とHpを決める
CDown::CDown(CCharacter3* parent, float y, float z)
{
	//親のポインタを保存
	SetParent(parent);

	//モデルポインタの設定
	CCharacter3::mpModel = &msModel;
	mScale = CVector(0.50f, 0.50f, 0.50f);
	mPosition = CVector(0.0f, y, z);
	Tag(ETag::ENOME);
}



CDown::~CDown()
{
	CTransform* parent = Parent();
	//ダウンエフェクトがなくなるときに、親がいたら親子関係を削除する
	if (parent != nullptr)
	{
		parent->RemoveChild(this);
	}
}



void CDown::Update()
{
	if (CPlayer::Instance()->GetStopFrag() == true)
	{
		return;
	}
	//親クラスの更新
	CTransform::Update();

	//CTransform::Update();
	mRotation = mRotation + CVector(0.0f, 1.0f, 0.0f);
}

void CDown::Render()
{
	CCharacter3::Render();
}



void CDown::LoadModel()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_EFFECT);
	}
}