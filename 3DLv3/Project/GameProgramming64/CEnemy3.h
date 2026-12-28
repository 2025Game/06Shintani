#pragma once
#ifndef CENEMY3_E
#define CENEMY3_E

#include "CXCharacter.h"
#include"CColliderLine.h"
#include"CCollisionManager.h"
#include"CState.h"
#include"CColliderCapsule.h"
#include"CInput.h"
#include"CEnemyBullet.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include "CEffect.h"
#include "CEnemySpawner.h"

class CEnemy3 :public CCharacter3
{
public:
	CEnemy3(const CVector& pos, const CVector& rot = CVector(), const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	~CEnemy3();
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
	CColliderCapsule mAttackRenge;//攻撃範囲のコライダ
	CCollider mExplotionRenge;//爆発範囲のコライダ
	CInput mInput;

	bool mBulletFlag = false;//弾を出したときにフラグを操作する
	bool mExplotionFrag = false;//爆発フラグ
	int mBulletCoolTime = 0;
	//モデルのインスタンス
	static CModel msModel;

	int mHp;//HP
	int mDebuffTime;//デバフ時間
	float mDebuff;//デバフ倍率(移動速度、回転速度)
	CVector mPoint;	//目標地点

};
#endif // !CENEMY3_E
