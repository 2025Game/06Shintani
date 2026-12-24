#pragma once
#ifndef CMETEO_E
#define CMETEO_E

#include "CXCharacter.h"
#include"CColliderLine.h"
#include"CCollisionManager.h"
#include"CState.h"
#include"CColliderCapsule.h"
#include"CInput.h"
#include"CEnemyBullet.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include"CHpItem.h"
#include"CShieldItem.h"
#include"CScoreItem.h"

class CMeteo :public CCharacter3
{
public:
	CMeteo(const CVector& pos, const CVector& rot = CVector(), const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	~CMeteo();
	void Update() override;
	//衝突処理
	//Collision(コライダ１,コライダ２)
	void Collision(CCollider* m, CCollider* o);
	//衝突処理
	void Collision();

	const CMatrix& FrameCombinedMatrix(const char* name);

	void Init(CModelX* model);

	void Render() override;
	//ダメージ処理
	void EnemyDamage(int hp) override;
	//デバフ処理
	void Debuff()override;
	//モデルロード
	static void LoadModel();
private:
	CColliderLine mColliderLine;
	//EState mState;//状態の保持
	CState* mpState;//状態待機
	//CColliderCapsule mColliderCapsule1;//カプセルコライダ
	CCollider mCollider;
	CInput mInput;
	//モデルのインスタンス
	static CModel msModel;

	int mHp;//HP

	CVector mPoint;	//目標地点

};
#endif // !CMETEO_E
