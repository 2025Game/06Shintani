#ifndef CDOWN_H
#define CDOWN_H
#include"CXCharacter.h"
#include"CColliderCapsule.h"
#include"CCollisionManager.h"
#include"CColliderTriangle.h"
#include"CGameScene.h"
#include"CPlayer.h"

class CXCaracter;

class CDown :public CCharacter3
{

public:
	//親とエフェクトの位置(上下と前)とHpを決める
	CDown(CCharacter3* parent, float y, float z);
	~CDown();
	void Update();
	
	void Render() override;
	
	//モデルロード
	static void LoadModel();
private:

	//モデルのインスタンス
	static CModel msModel;
	
};


#endif // !CDOWN_H
