#pragma once
#ifndef CGAMESCENE_H
#define CGAMESCENE_H

#include"CSceneBase.h"
#include"CModel.h"
#include"CColliderMesh.h"
#include"CCollisionManager.h"
#include"CUi.h"
#include"CInput.h"
class CMeteo;

#define MAX_METEO 10//生成する隕石の最大数

//ゲームシーン
class CGameScene :public CSceneBase
{
public:
	CGameScene();
	//シーン読み込み
	void Load();
	//シーンの更新処理
	void Update();
	static CUi* Ui();	//UIクラスのインスタンスを取得
	
private:
	CModel mBackGround;//背景モデル
	CColliderMesh mColliderMesh;//メッシュコライダ
	static CUi* spUi;	//UIクラスのポインタ
	int mTime=1; //経過時間(フレーム)
	CInput mInput;
	CMeteo* meteo[MAX_METEO];
	
};
#endif // !CGAMESCENE_H
