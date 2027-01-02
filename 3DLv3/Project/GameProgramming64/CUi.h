#pragma once
#include "CFont.h"
#include"CTexture.h"
/*
* CUi
* ユーザーインタフェースクラス
*/
enum class EHpType
{
	PLAYER_HP,
	BOSS_HP,
};
class CUi
{
public:
	void PosY(float f);	//高度の設定
	void PosX(float f);	//ピッチの設定
	void PosZ(float f);	//ヨ―の設定

	//ゲームクリア表示
	void Clear();

	//ゲームオーバー表示
	void Over();

	//スタート画面
	void Start();
	void Update();
	//Enemy(倒すべき敵の残り数)
	void EnemyCount(int enemy);
	//HPダメージ処理
	void HpDamage(EHpType type,int damage);
	//HPをセットする
	void SetHp(EHpType type,int hp);
	//現在のプレイヤーのHPを返す
	int GetPlayerHp();
	//プレイヤーのシールドダメージ処理
	void ShieldDamage(int damage);
	//プレイヤーのシールドをセットする
	void SetPlayerShield(int shield);
	//現在のシールドを返す
	int GetShield();
	//現在のデバフフラグを返す
	bool GetDebbufFrag();
	//プレイヤーのHPを回復する
	void AddPlayerHp(int hp);
	//プレイヤーのシールドを回復する
	void AddPlayerShield(int shield);
	CUi();
	//Time(時間)
	void Time(int time);
	//Score
	void Score(int score);
	//プレイヤーのデバフUI
	void DebuffFrag(bool frag);
	void Render();
	//クリアしてからの時間を取得する
	int GetClearTime();
	//ボスフラグを取得する
	bool GetBossFrag();
	//トータルスコアを取得する
	int GetTotalScore();
	//残り時間を取得し、その数字に応じて倍率を取得する
	float GetTimeScoreMag();
	//コンボ倍率を取得する
	float GetComboMag();
	//スコアアイテムを取ったか判別する
	bool SetBoolScoreItem(bool frag);
	//スコアアイテムの倍率を取得する
	float GetScoreItem();
private:
	float mPosX;	//高度　X座標
	float mPosY;	//高度　Y回転値
	float mPosZ;	//高度　Z回転値

	int mEnemy;	//敵の数

	int mPlayerHp;//プレイヤーのHP実数
	int mMaxPlayerHp;//プレイヤーの最大HP
	float mViewPlayerHp;//プレイヤーのUI用のHP
	int mPlayerShield;//プレイヤーのシールド実数
	int mMaxPlayerShield;//プレイヤーの最大HP
	float mViewPlayerShield;//プレイヤーのUI用のシールド

	int mBossHp;//ボスHP実数
	int mMaxBossHp;//ボスの最大HP
	float mViewBossHp;//UI用のボスHP

	int mTime;	//経過時間(フレーム)
	int mMin;//経過時間(分)
	int mSec1;//経過時間(秒1桁目)
	int mSec2;//経過時間(秒2桁目)

	int mScore; //スコア
	int mTotalScore;//トータルスコア
	float mTimeScoreMag;//残り時間によるスコア倍率
	float mComboScoreMag;//コンボ数によるスコア倍率
	float mScoreItemMag;//スコア倍率を上げるアイテムの倍率
	bool mScoreItemFrag = false;//スコアアイテムを取ったか判別するフラグ
	int mScoreItemTime;//スコアアイテムの発動時間

	int mDebuffTime;//デバフ時間
	int mDebuffFrashTime;//点滅時間
	int mClearTime;//クリアしてからの時間
	bool mPlayerDebuffFrag = false;//プレイヤーのデバフフラグ
	bool mDebuffTimeFrag = false;//デバフUIの点滅時間用

	bool mBossFrag = false;//ボス出現フラグ
	bool mBossHpStopFrag = false;//ボス登場時のHP演出のストップ

	CFont mFont;
	CFont mSfFont;//SFフォント
	CTexture mHpUI;//HPUI
	CTexture mScoreUI;//スコアUI
	CTexture mSkillUI;//スキルUI
	CTexture mTimeUI;//時間UI
	CTexture mDebuffUI;//デバフUI
	CTexture mClearUnderUI;//クリアUI（下）
	CTexture mClearLightUI;//クリアUI（右）
};
