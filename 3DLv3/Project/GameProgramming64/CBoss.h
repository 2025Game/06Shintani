#pragma once
#ifndef CBOSS_E
#define CBOSS_E

#include "CXCharacter.h"
#include"CColliderLine.h"
#include"CCollisionManager.h"
#include"CState.h"
#include"CColliderCapsule.h"
#include"CInput.h"
#include"CEnemyBullet.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include"CEnemySpawner.h"
#include"CEnemyShield.h"
#include"CDown.h"

class CAimLine;
class CBoss :public CCharacter3
{
public:
	CBoss(const CVector& pos, const CVector& rot = CVector(), const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	~CBoss();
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
	//ミサイル
	void Missile();
	//予測線
	void AimLine();
	//レーザー
	void Laser();
	//インスタンスを取得
	static CBoss* Instance();
	//aimを返す
	CAimLine* GetAimLine(int index);
	//レーザーフラグを操作する
	void SetLaserFrag(bool frag);
	//子供を解除する
	void RemoveChild(CTransform* child) override;
	//シールドが壊されたときにダウンする
	void BossDown();
	//クリアしているかを取得する
	bool GetClearFrag();
private:
	CColliderLine mColliderLine;
	//EState mState;//状態の保持
	CState* mpState;//状態待機
	CColliderCapsule mColliderCapsule1;//カプセルコライダ
	CColliderCapsule mColliderCapsule2;//カプセルコライダ
	CColliderCapsule mAttackRenge;//攻撃範囲のコライダ
	CInput mInput;

	bool mBulletFlag = false;//弾を出したときにフラグを操作する
	bool mChaseFrag = false;//追従弾を出たことを感知する
	bool mLaserFrag = false;//レーザーを出すことを検知する
	bool mDownFrag = false;//ボスがダウン状態かを判別する
	bool mClearFrag = false;//クリアフラグ
	int mBulletCoolTime = 0;
	//モデルのインスタンス
	static CModel msModel;
	static CBoss* spBoss;	//Bossクラスのポインタ
	int mHp;//HP
	int mSkillTime;//技を繰り出すまでの時間
	int mChaseBulletTime;//次の追従弾までの時間
	int mDownTime;//ボスのダウンが直るまでの時間
	CVector mPoint;	//目標地点
	CAimLine *aim[3];
	CEnemyShield* mpShield;
	CDown* mpDown;
};
#endif // !CBOSS_E
