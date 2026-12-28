#pragma once
#ifndef CENEMY2_E
#define CENEMY2_E

#include "CXCharacter.h"
#include"CColliderLine.h"
#include"CCollisionManager.h"
#include"CState.h"
#include"CColliderCapsule.h"
#include"CInput.h"
#include"CEnemyBullet.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include"CEnemyShield.h"
#include "CEnemySpawner.h"

class CEnemy2 :public CCharacter3
{
public:
	CEnemy2(const CVector& pos, const CVector& rot = CVector(), const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	~CEnemy2();
	void RemoveChild(CTransform* child) override;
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
	//CColliderCapsule mColliderCapsule2;//カプセルコライダ
	//CColliderCapsule mColliderCapsule3;//カプセルコライダ
	//CColliderCapsule mColliderCapsule4;//カプセルコライダ
	CCollider mCollider;
	CColliderCapsule mAttackRenge;//攻撃範囲のコライダ

	CInput mInput;

	bool mBulletFlag = false;//弾を出したときにフラグを操作する
	int mBulletCoolTime = 0;
	//モデルのインスタンス
	static CModel msModel;
	int mHp;//HP
	int mShieldCoolTime = 0;
	int mDebuffTime;//デバフ時間
	float mDebuff;//デバフ倍率(移動速度、回転速度)
	CVector mPoint;	//目標地点
	CEnemyShield* mpShield;
};
#endif // !CENEMY1_E
