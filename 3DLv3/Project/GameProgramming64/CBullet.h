#ifndef CBULLET_H
#define CBULLET_H
//キャラクタクラスのインクルード
#include "CCharacter3.h"
//三角形クラスのインクルード
#include "CTriangle.h"
#include "CCollider.h"
#include"CColliderCapsule.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include "CEffect.h"

/*
弾クラス
三角形を飛ばす
*/
class CBullet : public CCharacter3 {
public:
	void Collision();

	//衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o);

	CBullet(EBulletType type);
	//幅と奥行きの設定
	//Set(幅, 奥行)
	void Set(float w, float d);
	//更新
	void Update();
	//描画
	//void Render();
	//モデルロード
	static void LoadModel();
	//弾の種類によってホーミング倍率を変える
	float GetBulletMag();
private:
	//コライダ
	CCollider mCollider;

	//生存時間
	int mLife;

	//三角形
	CTriangle mT;

	//モデルのインスタンス
	static CModel msModel;//通常
	static CModel msDebuffModel;//デバフ
	static CModel msChaseModel;//追従ミサイル
	CColliderCapsule mColliderCapsule1;//カプセルコライダ
	CVector mPoint;	//目標地点
	bool mPointFrag=false;//目標が見つかったか確認するフラグ
	
};

#endif
