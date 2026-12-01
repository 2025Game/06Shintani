#ifndef CTASK_H
#define CTASK_H
class CTaskManager;
class CCollisionManager;


//識別タグ
enum class ETag
{
	ENOME,//未設定
	EPLAYER,//プレイヤー
	EBULLET,//弾
	EENEMY,//敵
	EENEMYBULLET,//敵の弾
	EATTACKRANGE,//攻撃範囲
	EPLAYERRANGE,//プレイヤーの範囲
};
//弾の種類
enum class EBulletType
{
	ENORMAL,//通常
	EDEBUFF,//デバフ
};
/*
タスククラス
タスクリストの要素
*/
class CTask {
	friend CTaskManager;
	friend CCollisionManager;
public:
	//衝突処理
	virtual void Collision() {}
	virtual void EnemyDamage(int hp) {};
	virtual void Debuff() {};
	//デフォルトコンストラクタ
	CTask()
		: mpNext(nullptr), mpPrev(nullptr), mPriority(0), mEnabled(true),mTag(ETag::ENOME) {}
	//デストラクタ virtualにしないと子クラスのデストラクタが呼ばれない
	virtual ~CTask() {}
	//更新
	virtual void Update() {}
	//描画
	virtual void Render() {}
	//タグの取得
	ETag& Tag() 
	{ 
		return mTag;
	}
	//弾の種類の取得
	EBulletType& BulletType()
	{
		return mBulletType;
	}
	//タグの設定
	//tag:識別タグ
	void Tag(ETag tag) { mTag = tag; }
	void BulletType(EBulletType type) { mBulletType = type; }
	//有効状態を設定
	void SetEnable(bool enable) { mEnabled = enable; }
protected:
	int mPriority;	//優先度
	bool mEnabled;	//有効フラグ
private:
	CTask* mpNext;//次のポインタ
	CTask* mpPrev;//前のポインタ
	ETag mTag;//識別タグ
	EBulletType mBulletType;//弾の種類
};



#endif
