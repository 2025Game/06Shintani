#pragma once
#ifndef  CMODELX_H//インクルードガード
#define CMODELX_H
#include <vector>//vectorクラスのインクルード（動的配列）
#include"CMatrix.h"//マトリクスクラスのインクルード
#include"CVector.h"
class CModelX;//CModelXクラスの宣言
class CModelXFrame;//CModelXFrameクラスの宣言
class CMesh;//CMeshクラスの宣言
class CMaterial;//マテリアルの宣言
class CSkinWeights;//スキンウェイトクラス
class CAnimationSet;//アニメーションセットクラス
class CAnimation;//アニメーションクラス
class CAnimationKey;//アニメーションキークラス
#define MODEL_FILE "res\\sample.blend.x"//入力ファイル名\

//領域開放をマクロ化
#define SAFE_DELETE_ARRAY(a) {if(a) delete[] a;a=nullptr;}
//配列のサイズ取得をマクロ化
#define ARRAY_SIZE(a) (sizeof(a)/sizeof(a[0]))
/*
Xファイル形式の3Dモデルデータをプログラムで認識する
*/
class CModelX
{
	friend CModelXFrame;
	friend CAnimationSet;
	friend CAnimation;
public:
	~CModelX();
	CModelX();
	void Render();
	//ノードの読み飛ばし
	void SkipNode();
	//ファイル読み込み
	void Load(const char* file);
	//単語の取り出し
	char* GetToken();
	char* Token();
	bool EOT();//トークンがなくなったらtrue
	//フレーム名に該当するフレームのアドレスを返す
	CModelXFrame* FindFrame(char* name);
private:
	char* mpPointer;//読み込み位置
	char mToken[1024];//取り出した単語の領域
	//cが区切り文字ならtrueを返す
	bool IsDelimiter(char c);
	std::vector<CModelXFrame*> mFrame;//フレームの配列
	//アニメーションセットの配列
	std::vector<CAnimationSet*> mAnimationSet;
};

//CModelXFrameクラスの定義
class CModelXFrame
{
	friend CModelX;
	friend CAnimation;
public:
	//コンストラクタ
	CModelXFrame(CModelX* model);
	//デストラクタ
	~CModelXFrame();
	void Render();
	const int Index();
private:
	std::vector<CModelXFrame*> mChild;//子フレームの配列
	CMatrix mTransformMatrix;//変換行列
	char* mpName;//フレーム名
	int mIndex;//フレーム番号
	CMesh* mpMesh;//Meshデータ
};

//CMeshクラスの定義
class CMesh
{
public:
	//コンストラクタ
	CMesh();
	//デストラクタ
	~CMesh();
	void Render();
	//読み込み処理
	void Init(CModelX* model);
private:
	int mVertexNum;//頂点数
	CVector* mpVertex;//頂点データ
	int mFaceNum;//面数
	int* mpVertexIndex;//面を構成する頂点インデックス
	int mNormalNum;//法線数
	CVector* mpNormal;//法線ベクトル
	int mMaterialNum;//マテリアル数
	int mMaterialIndexNum;//マテリアル番号数（面数）
	int* mpMaterialIndex;//マテリアル番号
	std::vector<CMaterial*> mMaterial;//マテリアルデータ
	//スキンウェイト
	std::vector<CSkinWeights*> mSkinWeigths;
};
/*
* CSkinWeights
* スキンウェイトクラス
*/
class CSkinWeights
{
	friend CModelX;
	friend CMesh;
public:
	CSkinWeights(CModelX* model);
	~CSkinWeights();
	const int& FrameIndex();
	const CMatrix& Offset();
private:
	char* mpFrameName;//フレーム名
	int mFrameIndex;//フレーム番号
	int mIndexNum;//頂点番号数
	int* mpIndex;//頂点番号配列
	float* mpWeight;//頂点ウェイト配列
	CMatrix mOffset;//オフセットマトリックス
};
/*
CAnimationSet
アニメーションセット
*/
class CAnimationSet
{
public:
	CAnimationSet(CModelX* model);
	~CAnimationSet();

private:
	//アニメーションセット名
	char* mpName;
	//アニメーション
	std::vector<CAnimation*> mAnimation;
};
/*
CAnimation
アニメーションクラス
*/
class CAnimation
{
	friend CAnimationSet;
public:
	CAnimation(CModelX* model);
	~CAnimation();
private:
	char* mpFrameName;//フレーム名
	int mFrameIndex;//フレーム番号
	int mKeyNum;//キー数（時間数）
	CAnimationKey* mpKey;//キーの配列
};

/*
CAnimationKey
アニメーションキークラス
*/
class CAnimationKey
{
	friend CAnimation;
	friend CAnimationSet;
private:
	//時間
	float mTime;
	//行列
	CMatrix mMatrix;
};
#endif // ! CMODELX_H//インクルードガード

