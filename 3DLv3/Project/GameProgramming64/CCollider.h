#ifndef CCOLLIDER_H
#define CCOLLIDER_H
//キャラクタクラスのインクルード
#include "CCharacter3.h"
class CCollisionManager;

/*
コライダクラス
衝突判定データ
*/
class CCollider : public CTransform ,public CTask,public CState {
	friend CCollisionManager;
public:
	//優先度の変更
	virtual void ChangePriority();

	//優先度の変更
	void ChangePriority(int priority);

	//CollisionTriangleSphere(三角コライダ, 球コライダ, 調整値)
	//retrun:true（衝突している）false(衝突していない)
	//調整値:衝突しない位置まで戻す値
	static bool CollisionTriangleSphere(CCollider* triangle,
		CCollider* sphere, CVector* adjust);

	//CollisionTriangleLine(三角コライダ, 線分コライダ, 調整値)
	//retrun:true（衝突している）false(衝突していない)
	//調整値:衝突しない位置まで戻す値
	static bool CollisionTriangleLine(CCollider* triangle, CCollider* line, CVector* adjust);

	//コライダタイプ
	enum class EType {
		ESPHERE,//球コライダ
		ETRIANGLE,//三角コライダ
		ELINE, //線分コライダ
		ECAPSULE,//カプセルコライダ
	};
	CCollider::EType Type();

	//デフォルトコンストラクタ
	CCollider();

	//衝突判定
	//Collision(コライダ1, コライダ2)
	//retrun:true（衝突している）false(衝突していない)
	static bool Collision(CCollider* m, CCollider* o);

	~CCollider();
	//コンストラクタ
	//CCollider(親, 親行列, 位置, 半径)
	CCollider(CCharacter3* parent, CMatrix* matrix,
		const CVector& position, float radius);
	//親ポインタの取得
	CCharacter3* Parent();
	//半径の設定
	void Radius(const float radius);
	//描画
	void Render();
	//カプセルコライダとカプセルコライダの衝突処理
	//static bool CollisionCapsuleCapsule(カプセル１、カプセル２、調整値)
	//調整値:カプセル１が衝突しない位置まで移動する移動量
	//戻り値:true衝突している false:衝突していない
	static bool CollisionCapsuleCapsule(CCollider* m, CCollider* o, CVector* adjust);
	static bool CollisionTriangleCapsule(
		const CVector& t0, const CVector& t1, const CVector& t2,
		const CVector& cs, const CVector& ce, float cr, CVector* adjust);
	static bool CollisionTriangleCapsule(CCollider* triangle, CCollider* c, CVector* adjust);
	
protected:
	EType mType;//コライダタイプ
	//頂点
	CVector mV[3];

	CCharacter3* mpParent;//親
	const CMatrix* mpMatrix;//親行列
	float mRadius;	//半径
};
#endif

