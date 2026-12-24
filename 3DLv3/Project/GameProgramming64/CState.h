#pragma once

class CCollider;
class CXCharacter;
class CCharacter3;
//状態の種類
enum class EState
{
	ENONE,//状態無し
	EIDLE,//待機
	EWALK,//歩き
	EATTACK,//攻撃
	EJUMP,//ジャンプ
	EDAMAGE//ダメージ
};
//弾の種類
enum class EBulletType
{
	ENORMAL,//通常
	EDEBUFF,//デバフ
	ECHASE,//追従
	ELASER,//レーザー
};
//スキルの種類
enum class ESkillType
{
	EHOMING,//ホーミング
	ESHIELD,//シールド
	EMISSILE,//ミサイル
	EMOVESPEED,//移動速度
	EDEBUFF,//デバフ
};
class CState
{
public:
	virtual ~CState() {};
	//状態の開始
	virtual void Start(CXCharacter* parent){};
	virtual void Start(CCharacter3* parent) {};
	virtual void Start() {};
	//状態の更新
	virtual void Update() {};
	//衝突処理
	//Collision(コライダ１、コライダ２)
	virtual void Collision(CCollider* m, CCollider* o) {};
	//敵のダメージ処理
	virtual void EnemyDamage(int hp) {};
	//弾の種類の設定
	void SetBulletType(EBulletType type) { mBulletType = type; }
	//弾の種類の取得
	EBulletType& BulletType()
	{
		return mBulletType;
	}
	//状態の所得
	EState State() 
	{
		return mState;
	}
	//デバフ処理
	virtual void Debuff() {};
protected:
	EState mState;//状態の種類
	CCharacter3* mpParent;//親のポインタ
	EBulletType mBulletType;//弾の種類

};
