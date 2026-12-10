#ifndef  CWARP_H
#define CWARP_H
#include"CCharacter3.h"
#include"CEnemy1.h"
#include"CEnemy2.h"
#include"CEnemy3.h"
#include"CEnemy4.h"
#include"CEnemy5.h"
#include"CBoss.h"
enum class EEnemyType
{
	ENEMY1,
	ENEMY2,
	ENEMY3,
	ENEMY4,
	ENEMY5,
	BOSS,
};

class CWarp:public CCharacter3
{
public:

	CWarp(EEnemyType type);
	//更新
	void Update();
	//モデルロード
	static void LoadModel();
	

private:
	
	//モデルのインスタンス
	static CModel msModel;
	EEnemyType mEnemyType;
	//ゲートの時間
	int mGateTime;
	//ゲートが最大まで開いたかを確認する
	bool mMaxGateFrag = false;
	//最大まで開いた後しばらく開いたままにするフラグ
	bool mGateIdleFrag = false;
	
};
#endif // ! WARP_H

