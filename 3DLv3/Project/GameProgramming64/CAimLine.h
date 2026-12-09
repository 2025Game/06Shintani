#ifndef CAIMLINE_H
#define CAIMLINE_H
//キャラクタクラスのインクルード
#include "CCharacter3.h"
//三角形クラスのインクルード
#include "CTriangle.h"
#include "CCollider.h"
#include"CColliderCapsule.h"
#include"CGameScene.h"
#include"CPlayer.h"
#include"CBoss.h"

/*
予測線クラス
弾の予測線を出す
*/
class CAimLine : public CCharacter3 
{
public:
	
	CAimLine(CCharacter3* parent);
	~CAimLine();
	//幅と奥行きの設定
	//Set(幅, 奥行)
	void Set(float w, float d);
	//更新
	void Update();
	//描画
	void Render();
	//モデルロード
	static void LoadModel();
	//レーザーの予測線のフラグ操作
	void SetBoolLaser(bool frag);
private:

	//生存時間
	int mLife;
	//追従時間
	int mChaseTime;
	//三角形
	CTriangle mT;

	//モデルのインスタンス
	static CModel msModel;
	CVector mPoint;	//目標地点
	int mBlinkTimer = 0;
	bool mVisibleFrag = true;
	bool mLaserFrag = false;
};

#endif
