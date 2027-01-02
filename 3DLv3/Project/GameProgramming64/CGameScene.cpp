#include"CGameScene.h"
#include"CCharacter3.h"
#include"CTaskManager.h"
#include"CXCharacter.h"
#include"CPlayer.h"
#include"CXPlayer.h"
#include"CCube.h"
#include"CCamera.h"
#include"CPaladin.h"
#include"CEnemy1.h"
#include"CEnemy2.h"
#include"CEnemy3.h"
#include"CEnemy4.h"
#include"CEnemy5.h"
#include"CBoss.h"
#include"CEnemySpawner.h"
#include"CWarp.h"
#include"CEnemyShield.h"
#include"CAimLine.h"
#include"CDown.h"
#include "CMeteo.h"
#include"CShieldItem.h"
#include"CHpItem.h"		
#include"CScoreItem.h"

//背景モデルデータの指定
#define MODEL_BACKGROUND "res\\Stage\\SpaceStage1.obj", "res\\Stage\\SpaceStage1.mtl"
//#define MODEL_BACKGROUND "res\\sky.obj", "res\\sky.mtl"



CGameScene::CGameScene()
	:CSceneBase(EScene::eGame)
{
	
}

CUi* CGameScene::spUi = nullptr;

CUi* CGameScene::Ui()
{
	return spUi;	//インスタンスのポインタを返す
}



void CGameScene::Load()
{
	/*
	モデルの読み込み
	*/
	//背景データの読み込み
	mBackGround.Load(MODEL_BACKGROUND);
	//プレイヤーモデルの読み込み
	CPlayer::LoadModel();
	//エネミーモデルの読み込み
	CEnemy1::LoadModel();
	CEnemy2::LoadModel();
	CEnemy3::LoadModel();
	CEnemy4::LoadModel();
	CEnemy5::LoadModel();
	CBoss::LoadModel();
	//弾モデルの読み込み
	CBullet::LoadModel();
	CEnemyBullet::LoadModel();
	//シールドモデルの読み込み
	CEnemyShield::LoadModel();
	//ワープの読み込み
	CWarp::LoadModel();
	//予測線の読み込み
	CAimLine::LoadModel();
	//エフェクトの読み込み
	CDown::LoadModel();
	//アイテムモデルの読み込み
	CMeteo::LoadModel();
	CShieldItem::LoadModel();
	CHpItem::LoadModel();
	CScoreItem::LoadModel();
	/*
	モデルの読み込み終了
	*/

	spUi = new CUi();	//UIクラスの生成
	//キャラのインスタンス作成
	CCharacter3* character = new CCharacter3();
	//mPlayerのインスタンス作成
	CCharacter3* chara = new CPlayer();
	chara->Render();
	chara->Position(CVector(10.0f, -1.0f, 10.0f));
	//キャラクタのモデルの設定
	character->Model(&mBackGround);
	mColliderMesh.Set(nullptr, nullptr, &mBackGround);
	
	


	//CXCharacter* shield = new CEnemyShield(nullptr);
	//shield->Position(CVector(0.0f, 10.0f, -30.0f));

	//パラディンのインスタンスを生成
	//CXCharacter* paladin = new CPaladin(CVector(0.0f,5.0f,-9.0f));
	
	//エネミー１のインスタンスを生成
	//CCharacter3* enemy1 = new CEnemy1(CVector(0.0f, 0.0f, 0.0f));
	//enemy1->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//エネミー2のインスタンスを生成
	//CCharacter3* enemy2 = new CEnemy2(CVector(0.0f, 0.0f, 0.0f));
	//enemy2->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//エネミー3のインスタンスを生成
	//CCharacter3* enemy3 = new CEnemy3(CVector(0.0f, 0.0f, 0.0f));
	//enemy3->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//エネミー4のインスタンスを生成
	//CCharacter3* enemy4 = new CEnemy4(CVector(0.0f, 0.0f, 0.0f));
	//enemy4->Position(CVector(0.0f, 10.0f, -60.0f));
	
    //エネミー5のインスタンスを生成
	//CCharacter3* enemy5 = new CEnemy5(CVector(0.0f, 0.0f, 0.0f));
	//enemy5->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//Bossのインスタンスを生成
	//CBoss::Instance();
	//CCharacter3* boss = new CBoss(CVector(0.0f, 0.0f, 0.0f));
	//boss->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//ワープのインスタンスを生成
	//Warp* warp = new Warp(EEnemyType::ENEMY1);
	//warp->Scale(CVector(0.1f, 0.1f, 0.1f));
	//warp->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//立方体インスタンスの生成
	//CCharacter3* cube = new CCube;
	//cube->Position(CVector(0.0f, 0.0f, -9.0f));
	//cube->Scale(CVector(10.0f, 0.5f, 10.0f));
	
	//隕石の生成
	/*
	for (int i = 0; i < MAX_METEO; i++)
	{
		meteo[i] = new CMeteo(CVector(0.0f, 0.0f, 0.0f));
		meteo[i]->Position(CVector(rand() % 300 - 150, rand() % 200 - 100, rand() % 300 - 150));
	}
	*/
	//CMeteo* meteo = new CMeteo(CVector(0.0f, 0.0f, 0.0f));
	//meteo->Position(CVector(0.0f, 10.0f, -30.0f));

	//シールド回復アイテムの生成
	//CShieldItem* s_item = new CShieldItem(CVector(0.0f, 0.0f, 0.0f));
	//s_item->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//HP回復アイテムの生成
	//CHpItem* h_item = new CHpItem(CVector(0.0f, 0.0f, 0.0f));
	//h_item->Position(CVector(0.0f, 10.0f, -30.0f));
	
	//スコア倍率を上げるアイテムの生成
	//CScoreItem* score_item = new CScoreItem(CVector(0.0f, 0.0f, 0.0f));
	//score_item->Position(CVector(0.0f, 10.0f, -30.0f));

	//カメラ位置の設定
	CCamera::Instance()->Scale(CVector(0.0f, 1.0f, -12.0f));
	//スポナーの生成
	CEnemySpawner::Instance();
	
}

void CGameScene::Update()
{
//カメラの設定
//gluLookAt(1.0f, 2.0f, 10.0f, 0.0f, 2.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	//削除フラグが立っているタスクを削除する
	CTaskManager::Instance()->Delete();
	//全キャラクタの更新
	CTaskManager::Instance()->Update();
	//衝突処理の呼び出し
	CTaskManager::Instance()->Collision();
	//カメラの更新
	CCamera::Instance()->Update();
	//スポナーの更新
	CEnemySpawner::Instance()->Update();
	//全キャラクタの描画
	CTaskManager::Instance()->Render();
	static bool isRenderCollision = true;
	static bool isPushDebugKey = false;
	if (mInput.Key(VK_SHIFT) && mInput.Key('0'))
	{
		if (!isPushDebugKey)
		{
			isRenderCollision = !isRenderCollision;
			isPushDebugKey = true;
				
		}
	}
	else
	{
		isPushDebugKey = false;
	}
	if (!isRenderCollision)
	{
		//コライダの描画
		CCollisionManager::Instance()->Render();
	}
	
	
	
	spUi->Time(mTime++);
	spUi->Render();	//UIの描画
	spUi->Update();//UIの更新
}