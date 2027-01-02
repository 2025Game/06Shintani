#ifndef CENENYSHIELD_H
#define CENENYSHIELD_H
#include"CXCharacter.h"
#include"CColliderCapsule.h"
#include"CCollisionManager.h"
#include"CColliderTriangle.h"
#include"CGameScene.h"
#include"CPlayer.h"

class CXCaracter;

class CEnemyShield :public CCharacter3
{

public:
	//親とシールドの位置(上下と前)とHpを決める
	CEnemyShield(CCharacter3* parent, float y,float z,int hp);
	~CEnemyShield();
	void Update();
	//衝突処理
	//Collision(コライダ１,コライダ２)
	void Collision(CCollider* m, CCollider* o);
	//衝突処理
	void Collision();

	void Render() override;
	//ダメージ処理
	void EnemyDamage(int hp) override;
	//モデルロード
	static void LoadModel();
private:

	//モデルのインスタンス
	static CModel msModel;
	static CModel msModelYellow;
	static CModel msModelRed;
	//CColliderCapsule mColliderCapsule1;//カプセルコライダ
	CCollider mCollider;
	//CColliderTriangle mCollider[6];
	int mHp;//HP
	int mMaxHp;//最大Hp
};


#endif // !CENENYSHIELD_H
