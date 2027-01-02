#include <stdio.h>
#include "CUi.h"
#include "CCamera.h"
#include"CWarp.h"
#include"CEnemySpawner.h"
#define HP_UI "UI\\HPUI.png"
#define SCORE_UI "UI\\ScoreUI.png"
#define SKILL_UI "UI\\SkillUI.png"
#define TIME_UI "UI\\TimeUI.png"
#define DEBUFF_UI "UI\\DebuffUI.png"
#define CLEAR_UNDER_UI "UI\\ClearUnderUI.png"
#define CLEAR_LIGHT_UI "UI\\ClearLightIUI.png"
#define HP_UI_SPPED 0.02f//ダメージを食らった時のHPUIの減少スピード
#define MAX_ENEMYCOUNT 3//何体倒せばボスが出るか
#define DEBBUF_TIME 300//デバフ時間
#define SCORE_ITEM_TIME 600//スコアアイテムの発動時間



CUi::CUi()
	: mTime(0)
	, mDebuffFrashTime(0)
	, mDebuffTime(0)
	, mMin(0)
	, mSec1(0)
	, mSec2(0)
	, mPlayerHp(0)
	, mMaxPlayerHp(0)
	, mViewPlayerHp(0)
	, mPlayerShield(0)
	, mMaxPlayerShield(0)
	, mViewPlayerShield(0)
	, mEnemy(MAX_ENEMYCOUNT)
	, mBossHp(0)
	, mMaxBossHp(0)
	, mViewBossHp(0)
	, mScore(0)
	, mTotalScore(0)
	, mScoreItemTime(SCORE_ITEM_TIME)
	, mTimeScoreMag(0)
	, mScoreItemMag(0)
	, mPosX(0.0f)
	, mPosY(0.0f)
	, mPosZ(0.0f)

{	//フォントファイルのロード
	mFont.Load("FontWhite.png", 1, 64);
	mSfFont.Load("FontWhite.png", 1, 64);//TODO SFフォントを探して入れる
	//UIのロード
	mHpUI.Load(HP_UI);//HP&ShieldのUI
	mScoreUI.Load(SCORE_UI);//ScoreのUI
	mSkillUI.Load(SKILL_UI);//SkillのUI
	mTimeUI.Load(TIME_UI);//TimeのUI
	mDebuffUI.Load(DEBUFF_UI);//DebuffのUI
	mClearUnderUI.Load(CLEAR_UNDER_UI);//クリアUI（下）
	mClearLightUI.Load(CLEAR_LIGHT_UI);//クリアUI（右）
}
void CUi::EnemyCount(int enemy)
{
	mEnemy -= enemy;
}

void CUi::HpDamage(EHpType type,int damage)
{
	
	if (type == EHpType::PLAYER_HP)
	{
		printf("ダメージを食らった");
		mPlayerHp -= damage;
		//ダメージを食らったらコンボを途切れさせる
		CPlayer::Instance()->ComboReset();
		if (mPlayerHp < 0)
		{
			mPlayerHp = 0;
		}
	}
	if (type == EHpType::BOSS_HP)
	{
		mBossHp -= damage;
		if (mBossHp < 0)
		{
			mBossHp = 0;
		}
	}
	
}

void CUi::SetHp( EHpType type,int hp)
{
	if (type == EHpType::PLAYER_HP)
	{
		mPlayerHp = hp;
		mMaxPlayerHp = hp;
		mViewPlayerHp = hp;
	}
	if (type == EHpType::BOSS_HP)
	{
		//mBossHp = hp;
		mMaxBossHp = hp;
		//mViewBossHp = hp;
	}
	
}

int CUi::GetPlayerHp()
{
	return mPlayerHp;
}



void CUi::ShieldDamage(int damage)
{
	printf("シールドが削られた");
	mPlayerShield -= damage;
	//ダメージを食らったらコンボを途切れさせる
	CPlayer::Instance()->ComboReset();
}
void CUi::SetPlayerShield(int shield)
{
	mPlayerShield = shield;
	mMaxPlayerShield = shield;
	mViewPlayerShield = shield;
}
int CUi::GetShield()
{
	return mPlayerShield;
}
bool CUi::GetDebbufFrag()
{
	return mPlayerDebuffFrag;
}
void CUi::AddPlayerHp(int hp)
{
	mPlayerHp += hp;
	//回復した際に最大HPを超えたら
	if (mPlayerHp > mMaxPlayerHp)
	{
		//HPを最大HPにする
		mPlayerHp = mMaxPlayerHp;
	}
}
void CUi::AddPlayerShield(int shield)
{
	if (CPlayer::Instance()->GetSkillLevel(ESkillType::ESHIELD) > mMaxPlayerShield)
	{
		mMaxPlayerShield++;
	}
	mPlayerShield += shield;
	//回復した際に最大シールドを超えたら
	if (mPlayerShield > mMaxPlayerShield)
	{
		//HPを最大シールドにする
		mPlayerShield = mMaxPlayerShield;
	}
}
void CUi::Time(int time)
{
	mTime = time;
}

void CUi::Score(int score)
{
	mScore += score*GetComboMag()*GetScoreItem();
}

void CUi::Update()
{
	//クリアフラグが立っていなければ
	if (CBoss::Instance()->GetClearFrag() == false)
	{
		//時間を計測する
		//時間UI
		mSec1 = mTime / 60 % 10;
		mSec2 = mTime / 60 / 10 % 6;
		mMin = mTime / 60 / 10 / 6;
	}
	//クリアフラグが立ったら
	else 
	{
		//クリアしてからの時間を計測する
		mClearTime++;
	}
	

	//HP、シールドがゆっくり減っていくように見せる
	//プレイヤーのHP
	if (mViewPlayerHp > mPlayerHp)
	{
		mViewPlayerHp -=HP_UI_SPPED;

		if (mViewPlayerHp < mPlayerHp)
		{
			mViewPlayerHp = (float)mPlayerHp;
		}
	}
	//ボスのHP
	if (mViewBossHp > mBossHp)
	{
		mViewBossHp -= HP_UI_SPPED*3;

		if (mViewBossHp < mBossHp)
		{
			mViewBossHp = (float)mBossHp;
		}
	}
	//プレイヤーのシールド
	if (mViewPlayerShield > mPlayerShield)
	{
		mViewPlayerShield -= HP_UI_SPPED;

		if (mViewPlayerShield < mPlayerShield)
		{
			mViewPlayerShield = (float)mPlayerShield;
		}
	}
	//デバフフラグがtrueだったら
	if (mPlayerDebuffFrag == true)
	{
		mDebuffTime--;
		//デバフ時間が終わったら
		if (mDebuffTime <= 0)
		{
			//デバフを解除する
			mPlayerDebuffFrag = false;
		}
	}

	//敵を指定数倒したら
	if (mEnemy <= 0)
	{
		
		if (mBossFrag==false)
		{
			CEnemySpawner::Instance()->BossSpawn();
			CEnemySpawner::Instance()->SetSpawnFrag(true);
			mBossFrag = true;
		}
		
	}

	//スコアアイテムを取ったら
	if (mScoreItemFrag == true)
	{
		//スコアアイテムの効果時間を減らす
		mScoreItemTime--;
		//効果時間が終わったら
		if (mScoreItemTime <= 0)
		{
			//効果をなくす
			mScoreItemFrag = false;
		}
	}
}
void CUi::DebuffFrag(bool frag)
{
	mPlayerDebuffFrag = frag;
	if (mPlayerDebuffFrag == true)
	{
		mDebuffTime = DEBBUF_TIME;
	}
}
void CUi::Render()
{
	
	//クリアしてから4秒立っていなければ描画する
	if (GetClearTime()<=240)
	{
		CCamera::Start(0, 800, 0, 600);	//2D描画開始
		//文字列編集エリアの作成
		char buf[64];

		//mClearLightUI.DrawImage(550.0f, 800.0f, 0.0f, 600.0f, 1160, 1670, 940, 0);
		//mClearUnderUI.DrawImage(0.0f, 560.0f, 0.0f, 195.0f, 0, 1160, 940, 640);
		//UIの表示
		mScoreUI.DrawImage(300.0f, 600.0f, 550.0f, 605.0f, 115, 2100, 520, 190);
		mSkillUI.DrawImage(450.0f, 800.0f, 0.0f, 50.0f, 25 ,1000 ,260 ,120);
		mTimeUI.DrawImage(0.0f, 300.0f, 550.0f, 605.0f, 60, 2130, 560, 110);

		//スキルUI
		//TODO 各スキルのレベルによって表示を変える
		
		//スキル1(追尾)
		//文字列の設定
		sprintf(buf,"LV:%i", CPlayer::Instance()->GetSkillLevel(ESkillType::EHOMING));
		//文字列の描画
		mFont.Draw(483, 15, 5, 10, buf);
		//スキル2(シールド)
		//文字列の設定
		sprintf(buf, "LV:%i", CPlayer::Instance()->GetSkillLevel(ESkillType::ESHIELD));
		//文字列の描画
		mFont.Draw(548, 15, 5, 10, buf);
		//スキル3(ミサイル)
		//文字列の設定
		sprintf(buf, "LV:%i", CPlayer::Instance()->GetSkillLevel(ESkillType::EMISSILE));
		//文字列の描画
		mFont.Draw(613, 15, 5, 10, buf);
		//スキル4(移動速度)
		//文字列の設定
		sprintf(buf, "LV:%i", CPlayer::Instance()->GetSkillLevel(ESkillType::EMOVESPEED));
		//文字列の描画
		mFont.Draw(678, 15, 5, 10, buf);
		//スキル5(デバフ)
		//文字列の設定
		sprintf(buf, "LV:%i", CPlayer::Instance()->GetSkillLevel(ESkillType::EDEBUFF));
		//文字列の描画
		mFont.Draw(743, 15, 5, 10, buf);

		// プレイヤーのHP割合
		float player_hp_rate = (float)mPlayerHp / mMaxPlayerHp;

		if (player_hp_rate < 0.0f) player_hp_rate = 0.0f;
		if (player_hp_rate > 1.0f) player_hp_rate = 1.0f;
		// ボスのHP割合
		float boss_hp_rate = (float)mBossHp / mMaxBossHp;

		if (boss_hp_rate < 0.0f) boss_hp_rate = 0.0f;
		if (boss_hp_rate > 1.0f) boss_hp_rate = 1.0f;

		// プレイヤーのシールド割合
		float shield_rate = (float)mPlayerShield / mMaxPlayerShield;

		if (shield_rate < 0.0f) shield_rate = 0.0f;
		if (shield_rate > 1.0f) shield_rate = 1.0f;
		//プレイヤーのShieldUIの裏を作成
		// 色を灰色にする
		glColor4f(0.8f, 0.8f, 0.8f, 1.0f);
		glBegin(GL_QUADS);
		float shield_x = 30.0f;
		float shield_y = 25.0f;
		float shield_width = CPlayer::Instance()->GetSkillLevel(ESkillType::ESHIELD) * 60.0f;
		float view_shield_width = 300.0f;
		float shield_height = 15.0f;
		glVertex2f(shield_x, shield_y);
		glVertex2f(shield_x + view_shield_width, shield_y);
		glVertex2f(shield_x + view_shield_width, shield_y + shield_height);
		glVertex2f(shield_x, shield_y + shield_height);

		//HPUIの裏を作成
		//プレイヤー
		glBegin(GL_QUADS);
		float player_hp_x = 30.0f;
		float player_hp_y = 5.0f;

		float player_hp_width = 300.0f;
		float player_hp_height = 15.0f;
		glVertex2f(player_hp_x, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width, player_hp_y + player_hp_height);
		glVertex2f(player_hp_x, player_hp_y + player_hp_height);

		glEnd();

		if (mBossFrag == true)
		{
			if (mViewBossHp <= mMaxBossHp)
			{
				if (mBossHpStopFrag == false)
				{
					mViewBossHp += 0.5;
				}

			}
			else
			{
				if (mBossHpStopFrag == false)
				{
					mBossHp = mMaxBossHp;
					mBossHpStopFrag = true;
				}

			}

			//ボスのHPUI
			glBegin(GL_QUADS);
			float boss_hp_x = 250.0f;
			float boss_hp_y = 500.0f;

			float boss_hp_width = 300.0f;
			float boss_hp_height = 15.0f;
			glVertex2f(boss_hp_x, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width, boss_hp_y + boss_hp_height);
			glVertex2f(boss_hp_x, boss_hp_y + boss_hp_height);

			glEnd();
			//ボスのHP減少UI
			float view_boss_hp_rate = mViewBossHp / mMaxBossHp;

			// 色をオレンジ色にする
			glColor4f(1.0f, 0.5f, 0.0f, 1.0f);

			glBegin(GL_QUADS);

			glVertex2f(boss_hp_x, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width * view_boss_hp_rate, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width * view_boss_hp_rate, boss_hp_y + boss_hp_height);
			glVertex2f(boss_hp_x, boss_hp_y + boss_hp_height);

			glEnd();
			// 色を緑にする
			glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
			// ボスのHPによって色変更
			if (boss_hp_rate > 0.7f)
			{
				glColor3f(0.0f, 1.0f, 0.0f); // 緑
			}
			else if (boss_hp_rate > 0.3f)
			{
				glColor3f(1.0f, 1.0f, 0.0f); // 黄
			}
			else
			{
				glColor3f(1.0f, 0.0f, 0.0f); // 赤
			}
			// HPバー描画
			glBegin(GL_QUADS);

			glVertex2f(boss_hp_x, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width * boss_hp_rate, boss_hp_y);
			glVertex2f(boss_hp_x + boss_hp_width * boss_hp_rate, boss_hp_y + boss_hp_height);
			glVertex2f(boss_hp_x, boss_hp_y + boss_hp_height);

			glEnd();
			// 色を白にする
			glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

			//ボスの名前UIの表示
			//文字列の設定
			sprintf(buf, "BOSS:ADOON");
			//文字列の描画
			mFont.Draw(340, 530, 7, 14, buf);
			glEnd();
		}

		//プレイヤーのシールドの耐久値減少用UI
		float view_shield_rate = mViewPlayerShield / mMaxPlayerShield;

		// 色をオレンジ色にする
		glColor4f(1.0f, 0.5f, 0.0f, 1.0f);

		glBegin(GL_QUADS);

		glVertex2f(shield_x, shield_y);
		glVertex2f(shield_x + shield_width * view_shield_rate, shield_y);
		glVertex2f(shield_x + shield_width * view_shield_rate, shield_y + shield_height);
		glVertex2f(shield_x, shield_y + shield_height);

		glEnd();
		//HPの減少用UI
		//プレイヤー
		float view_player_hp_rate = mViewPlayerHp / mMaxPlayerHp;

		// 色をオレンジ色にする
		glColor4f(1.0f, 0.5f, 0.0f, 1.0f);

		glBegin(GL_QUADS);

		glVertex2f(player_hp_x, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width * view_player_hp_rate, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width * view_player_hp_rate, player_hp_y + player_hp_height);
		glVertex2f(player_hp_x, player_hp_y + player_hp_height);

		glEnd();


		// プレイヤーのシールドバー描画
		// 色を青にする
		
		glColor4f(0.0f, 1.0f, 1.0f, 1.0f);
		glBegin(GL_QUADS);

		glVertex2f(shield_x, shield_y);
		glVertex2f(shield_x + shield_width * shield_rate, shield_y);
		glVertex2f(shield_x + shield_width * shield_rate, shield_y + shield_height);
		glVertex2f(shield_x, shield_y + shield_height);

		glEnd();
		// 色を緑にする
		glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
		// プレイヤーのHPによって色変更
		if (player_hp_rate > 0.7f)
		{
			glColor3f(0.0f, 1.0f, 0.0f); // 緑
		}
		else if (player_hp_rate > 0.3f)
		{
			glColor3f(1.0f, 1.0f, 0.0f); // 黄
		}
		else
		{
			glColor3f(1.0f, 0.0f, 0.0f); // 赤
		}
		// HPバー描画
		glBegin(GL_QUADS);

		glVertex2f(player_hp_x, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width * player_hp_rate, player_hp_y);
		glVertex2f(player_hp_x + player_hp_width * player_hp_rate, player_hp_y + player_hp_height);
		glVertex2f(player_hp_x, player_hp_y + player_hp_height);

		glEnd();



		// 色を白にする
		glColor4f(1.0f, 1.0f, 1.0f, 1.0f);


		//デバフUIの表示

		if (mPlayerDebuffFrag == true)
		{
			if (mDebuffTimeFrag == false)
			{
				//デバフUIを表示させる
				mDebuffUI.DrawImage(250.0f, 300.0f, 45.0f, 85.0f, 220, 1100, 990, 150);
			}

		}
		//デバフ時間が残り3分の1になったら
		if (mDebuffTime <= DEBBUF_TIME / 3)
		{
			//デバフUIを点滅させる
			mDebuffFrashTime++;
			if (mDebuffFrashTime >= 20)
			{
				mDebuffFrashTime = 0;
				mDebuffTimeFrag = !mDebuffTimeFrag;
			}
		}
		else
		{
			mDebuffFrashTime = 0;
			mDebuffTimeFrag = false;
		}
		//HPUIの表示
		mHpUI.DrawImage(0.0f, 350.0f, 0.0f, 50.0f, 60, 2130, 520, 230);
		//Scoreの表示
		//文字列の設定
		sprintf(buf, "SCORE:%d", mScore);
		//文字列の描画
		mFont.Draw(320, 580, 8, 16, buf);
		//Timeの表示
		//文字列の設定
		sprintf(buf, "%d:%d%d", mMin, mSec2, mSec1);
		//文字列の描画
		mFont.Draw(120, 580, 8, 16, buf);
		//EnemyCountの表示
		// //文字列の設定
		sprintf(buf, "--MISSION--");
		//文字列の描画
		mFont.Draw(20, 530, 7, 14, buf);
		//文字列の設定
		sprintf(buf, " ENEMY %d/%d", mEnemy, MAX_ENEMYCOUNT);
		//文字列の描画
		mFont.Draw(20, 500, 6, 12, buf);

		//描画色の設定（緑色の半透明）
		glColor4f(0.0f, 1.0f, 0.0f, 0.5f);

		//Y座標の表示
		//文字列の設定
		sprintf(buf, "X:%7.2f", mPosX);
		//文字列の描画
		mFont.Draw(650, 130, 8, 16, buf);

		//X軸回転値の表示
		//文字列の設定
		sprintf(buf, "Y:%7.2f", mPosY);
		//文字列の描画
		mFont.Draw(650, 100, 8, 16, buf);

		//Y軸回転値の表示
		//文字列の設定
		sprintf(buf, "Z:%7.2f", mPosZ);
		//文字列の描画
		mFont.Draw(650, 70, 8, 16, buf);


		CCamera::End();	//2D描画終了
	}
	//クリアから６秒立ったら
	if(GetClearTime() >= 360)
	{
		CCamera::Start(0, 800, 0, 600);	//2D描画開始
		//ゲームクリア
		mFont.Draw(100, 500, 18, 36, "GAME CLEAR!");
		//クリアUI（右）
		static float  light_l=750, light_r=1000, light_b=0, light_t=600;
		if (light_l >= 555)
		{
			light_l-=5;
		}
		if (light_r >= 805)
		{
			light_r-=5;
		}
		
		mClearLightUI.DrawImage(light_l, light_r, light_b, light_t, 1160, 1670, 940, 0);
		//クリアUI（下）
		static float  under_l = 0, under_r = 560, under_b = -200, under_t = -5;
		if (under_b <= -5)
		{
			under_b+=5;
		}
		if (under_t <= 190)
		{
			under_t+=5;
		}
		mClearUnderUI.DrawImage(under_l,under_r, under_b, under_t, 0, 1160, 940, 640);


		CCamera::End();	//2D描画終了
	}
	//クリアから7秒立ったら
	if (GetClearTime() >= 420)
	{
		CCamera::Start(0, 800, 0, 600);	//2D描画開始
		//文字列編集エリアの作成
		char buf[64];
		//リザルト
		mFont.Draw(630, 565, 12, 24, "RESULT");
		//文字列の設定
		sprintf(buf, "SCORE:%d", mScore);
		//文字列の描画
		mFont.Draw(620, 495, 7, 14, buf);
		//リザルト
		mFont.Draw(655, 225, 9, 18, "TOTAL");
		//文字列の設定
		sprintf(buf, "%d", GetTotalScore());
		//文字列の描画
		mFont.Draw(655, 190, 9, 18, buf);
		CCamera::End();	//2D描画終了
	}
}

int CUi::GetClearTime()
{
	return mClearTime;
}

bool CUi::GetBossFrag()
{
	return mBossFrag;
}

int CUi::GetTotalScore()
{
	//TODO スコアの名前を書く
	//トータルスコア=基本スコア×時間倍率×
	mTotalScore = mScore * GetTimeScoreMag();

	return mTotalScore;
}

float CUi::GetComboMag()
{
	//コンボ数によってスコア倍率を変える
	mComboScoreMag = 1+CPlayer::Instance()->GetCombo()*0.01;

	return mComboScoreMag;
}

bool CUi::SetBoolScoreItem(bool frag)
{
	return mScoreItemFrag=frag;
}



float CUi::GetScoreItem()
{
	//アイテムを取っていなかったら
	if (mScoreItemFrag == false)
	{
		//等倍
		mScoreItemMag = 1.0f;
	}
	//取っていたら
	else
	{
		//1.5倍
		mScoreItemMag = 1.5f;
	}

	return mScoreItemMag;
}

float CUi::GetTimeScoreMag()
{
	//時間によって倍率を変える
	
	//3分以上経っていたら
	if (mTime >= 10800)
	{
		mTimeScoreMag = 1.0f;
	}
	//2分半経っていたら
	else if (mTime >= 9000)
	{
		mTimeScoreMag = 1.2f;
	}
	//2分経っていたら
	else if (mTime >= 7200)
	{
		mTimeScoreMag = 1.5f;
	}
	//1分半経っていたら
	else if (mTime >= 5400)
	{
		mTimeScoreMag = 2.0f;
	}
	//1分半以内だったら
	else
	{
		mTimeScoreMag = 2.5f;
	}
	
	return mTimeScoreMag;
}

void CUi::Start()
{
	mFont.Draw(36, 300, 18, 36, "START PUSH ENTER KEY!");
}

void CUi::Clear()
{
	mFont.Draw(36, 300, 18, 36, "GAME CLEAR!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::Over()
{
	mFont.Draw(36, 300, 18, 36, "GAME OVER!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::PosX(float f)
{
	mPosX = f;
}

void CUi::PosY(float f)
{
	mPosY = f;
}

void CUi::PosZ(float f)
{
	mPosZ = f;
}
