#ifndef CENEMYBULLET_H
#define CENEMYBULLET_H
//キャラクタクラスのインクルード
#include "CCharacter3.h"
//三角形クラスのインクルード
#include "CTriangle.h"
#include "CCollider.h"
#include"CColliderCapsule.h"
#include"CGameScene.h"
#include"CEnemy1.h"
#include"CEnemy2.h"
#include"CEnemy3.h"
#include"CEnemy4.h"
#include"CEnemy5.h"



/*
弾クラス
三角形を飛ばす
*/
class CEnemyBullet : public CCharacter3 {
public:
	void Collision();

	//衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o);

	CEnemyBullet(EBulletType type);
	//幅と奥行きの設定
	//Set(幅, 奥行)
	void Set(float w, float d);
	//更新
	void Update();
	//描画
	//void Render();
	//モデルロード
	static void LoadModel();
private:
	//コライダ
	CCollider mCollider;

	//生存時間
	int mLife;
	//追従時間
	int mChaseTime;
	//三角形
	CTriangle mT;

	//モデルのインスタンス
	static CModel msModel;
	static CModel msDebuffModel;
	static CModel msChaseModel;
	static CModel msLaserModel;
	CVector mPoint;	//目標地点
	CColliderCapsule mColliderCapsule1;//カプセルコライダ
};

#endif
