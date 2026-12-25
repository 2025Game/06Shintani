
#ifndef CCHARACTER3_H
#define CCHARACTER3_H
//変換行列クラスのインクルード
#include "CTransform.h"
//モデルクラスのインクルード
#include "CModel.h"
#include "CTask.h"
#include"CState.h"

class CCollider;
/*
キャラクタークラス
ゲームキャラクタの基本的な機能を定義する
*/
class CCharacter3 : public CTransform, public CTask ,public CState{
public:
	//コンストラクタ
	CCharacter3(int priority);

	//衝突処理
	virtual void Collision(CCollider* m, CCollider* o) {}

	//コンストラクタ
	CCharacter3();

	//デストラクタ
	~CCharacter3();

	//状態の取得
	EState& State();
	//モデルの設定
	//Model(モデルクラスのポインタ)
	void Model(CModel* m);
	//描画処理
	void Render();
	//デバッグ用の描画処理
	void RenderDebug(float r,float g,float b);
	// モデルの傾きを更新
	void UpdateModelTilt(bool left, bool right);
protected:
	CModel* mpModel; //モデルのポインタ
	EState mState;//状態の種類
	// モデルの傾き
	float mModelTilt = 0.0f;

};

#endif


