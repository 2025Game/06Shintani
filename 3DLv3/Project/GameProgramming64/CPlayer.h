#pragma once
#ifndef CPLAYER_E
#define CPLAYER_E

#include "CXCharacter.h"
#include"CColliderLine.h"
#include"CCollisionManager.h"
#include"CPlayerIdle.h"
#include"CPlayerWalk.h"
#include"CPlayerAttack.h"
#include"CPlayerJump.h"
#include"CState.h"
#include"CColliderCapsule.h"
#include"CInput.h"
#include"CBullet.h"
#include"CGameScene.h"

class CPlayer :public CCharacter3
{
public:
	CPlayer();
	void Update() override;
	//衝突処理
	//Collision(コライダ１,コライダ２)
	void Collision(CCollider* m, CCollider* o);
	//衝突処理
	void Collision();

	const CMatrix& FrameCombinedMatrix(const char* name);

	void Init(CModelX* model);

	void Render() override;
	
	//プレイヤーのポインタの取得
	static CPlayer* Instance();
	//デバフ処理
	void Debuff()override;
	//モデルロード
	static void LoadModel();
	//コンボ数を増やす
	void Combo();
	//コンボ数を取得する
	int GetCombo();
	//被弾したときにコンボをリセット
	void ComboReset();
	//スキルレベルを上げる
	void AddSkillLevel(ESkillType type);
	//スキルレベルの取得
	int GetSkillLevel(ESkillType type);
	//時を止めるフラグを取得する
	bool GetStopFrag();
private:
	CColliderLine mColliderLine;
	//EState mState;//状態の保持
	CState* mpState;//状態待機
	std::unique_ptr<CPlayerIdle> mpIdle;//待機状態
	std::unique_ptr<CPlayerWalk> mpWalk;//歩く状態
	std::unique_ptr<CPlayerAttack> mpAttack;//攻撃状態
	std::unique_ptr<CPlayerJump> mpJump;//ジャンプ状態
	CColliderCapsule mColliderCapsule1;//カプセルコライダ
	//CColliderCapsule mColliderCapsule2;//カプセルコライダ
	//CColliderCapsule mColliderCapsule3;//カプセルコライダ
	CColliderCapsule mPlayerRenge;//範囲のコライダ
	CInput mInput;

	bool mBulletFlag = false;//弾を出したときにフラグを操作する
	int mBulletCoolTime = 0;
	//モデルのインスタンス
	static CModel msModel;
	//プレイヤーのインスタンス
	static CPlayer* spInstance;
	//コンボ数
	int mCombo;
	//スキルレベル
	int mHomingLevel;//ホーミングレベル
	int mShieldLevel;//シールドレベル
	int mMissileLevel;//ミサイルレベル
	int mMoveSpeedLevel;//移動速度レベル
	int mDebuffLevel;//デバフレベル
	int mChaseBulletTime;//ミサイルの発射間隔

	bool mTimeStop = false;//時間を止めるフラグ
	bool isPushStopTimer = false;
	int mTimeStopTimer;//止めれる時間
};
#endif // !CXPLAYER_E
