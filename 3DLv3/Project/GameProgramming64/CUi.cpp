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
#define MAX_HP 5 //プレイヤーのHP
#define HP_UI_SPPED 0.02f//ダメージを食らった時のHPUIの減少スピード
#define MAX_SHIELD 5 //プレイヤーのシールド耐久値
#define MAX_ENEMYCOUNT 10//何体倒せばボスが出るか
#define DEBBUF_TIME 300//デバフ時間

CUi::CUi()
	: mTime(0)
	, mDebuffFrashTime(0)
	, mDebuffTime(0)
	, mMin(0)
	, mSec1(0)
	, mSec2(0)
	, mHp(MAX_HP)
	, mViewHp(MAX_HP)
	, mShield(MAX_SHIELD)
	, mViewShield(MAX_SHIELD)
	, mEnemy(MAX_ENEMYCOUNT)
	, mScore(0)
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
}
void CUi::EnemyCount(int enemy)
{
	mEnemy -= enemy;
}

void CUi::HpDamage(int damage)
{
	printf("ダメージを食らった");
	mHp -= damage;
	if (mHp < 0)
	{
		mHp = 0;
	}
}

int CUi::Hp()
{
	return mHp;
}



void CUi::ShieldDamage(int damage)
{
	printf("シールドが削られた");
	mShield -= damage;
}
int CUi::Shield()
{
	return mShield;
}
bool CUi::DebbufFrag()
{
	return mPlayerDebuffFrag;
}
void CUi::Time(int time)
{
	mTime = time;
}

void CUi::Score(int score)
{
	mScore += score;
}

void CUi::Update()
{
	//時間UI
	mSec1 = mTime / 60 % 10;
	mSec2 = mTime / 60 / 10 %6;
	mMin = mTime  / 60 / 10 / 6;

	//HP、シールドがゆっくり減っていくように見せる
	//HP
	if (mViewHp > mHp)
	{
		mViewHp -=HP_UI_SPPED;

		if (mViewHp < mHp)
		{
			mViewHp = (float)mHp;
		}
	}
	//シールド
	if (mViewShield > mShield)
	{
		mViewShield -= HP_UI_SPPED;

		if (mViewShield < mShield)
		{
			mViewShield = (float)mShield;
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

	if (mEnemy <= 0)
	{
		static bool BossFlag = false;
		if (!BossFlag)
		{
			CWarp* warp = new CWarp(EEnemyType::BOSS);
			warp->Scale(CVector(5.0f, 5.0f, 5.0f));
			warp->Position(CVector(rand() % 150 - 150, rand() % 150 - 150, rand() % 150 - 150));
			CVector warpPos = warp->Position();
			CEnemySpawner::Instance()->SetSpawnFrag(true);
			BossFlag = true;
			//TODO ボスを出す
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
	CCamera::Start(0, 800, 0, 600);	//2D描画開始
	//文字列編集エリアの作成
	char buf[64];

	//UIの表示
	mScoreUI.DrawImage(300.0f, 600.0f, 550.0f, 605.0f, 115, 2100, 520, 190);
	mSkillUI.DrawImage(500.0f, 800.0f, 0.0f, 50.0f, 210, 1840, 580, 275);
	mTimeUI.DrawImage(0.0f, 300.0f, 550.0f, 605.0f, 60, 2130, 560, 110);

	// HP割合
	float hp_rate = (float)mHp / MAX_HP;

	if (hp_rate < 0.0f) hp_rate = 0.0f;
	if (hp_rate > 1.0f) hp_rate = 1.0f;
	
	// シールド割合
	float shield_rate = (float)mShield / MAX_SHIELD;

	if (shield_rate < 0.0f) shield_rate = 0.0f;
	if (shield_rate > 1.0f) shield_rate = 1.0f;
	//ShieldUIの裏を作成
	// 色を灰色にする
	glColor4f(0.8f, 0.8f, 0.8f, 1.0f);
	glBegin(GL_QUADS);
	float shield_x = 30.0f;
	float shield_y = 25.0f;

	float shield_width = 300.0f;
	float shield_height = 15.0f;
	glVertex2f(shield_x, shield_y);
	glVertex2f(shield_x + shield_width, shield_y);
	glVertex2f(shield_x + shield_width, shield_y + shield_height);
	glVertex2f(shield_x, shield_y + shield_height);

	//HPUIの裏を作成
	glBegin(GL_QUADS);
	float hp_x = 30.0f;
	float hp_y = 5.0f;

	float hp_width = 300.0f;
	float hp_height = 15.0f;
	glVertex2f(hp_x, hp_y);
	glVertex2f(hp_x + hp_width, hp_y);
	glVertex2f(hp_x + hp_width, hp_y + hp_height);
	glVertex2f(hp_x, hp_y + hp_height);

	glEnd();
	//シールドの耐久値減少用UI
	float view_shield_rate = mViewShield / MAX_SHIELD;

	// 色をオレンジ色にする
	glColor4f(1.0f, 0.5f, 0.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(shield_x, shield_y);
	glVertex2f(shield_x + shield_width * view_shield_rate, shield_y);
	glVertex2f(shield_x + shield_width * view_shield_rate, shield_y + shield_height);
	glVertex2f(shield_x, shield_y + shield_height);

	glEnd();
	//HPの減少用UI
	float view_hp_rate = mViewHp / MAX_HP;

	// 色をオレンジ色にする
	glColor4f(1.0f, 0.5f, 0.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(hp_x, hp_y);
	glVertex2f(hp_x + hp_width * view_hp_rate, hp_y);
	glVertex2f(hp_x + hp_width * view_hp_rate, hp_y + hp_height);
	glVertex2f(hp_x, hp_y + hp_height);

	glEnd();
	// シールドバー描画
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
	// HPによって色変更
	if (hp_rate > 0.7f)
	{
		glColor3f(0.0f, 1.0f, 0.0f); // 緑
	}
	else if (hp_rate > 0.3f)
	{
		glColor3f(1.0f, 1.0f, 0.0f); // 黄
	}
	else
	{
		glColor3f(1.0f, 0.0f, 0.0f); // 赤
	}
	// HPバー描画
	glBegin(GL_QUADS);
	
	glVertex2f(hp_x, hp_y);
	glVertex2f(hp_x + hp_width * hp_rate, hp_y);
	glVertex2f(hp_x + hp_width * hp_rate, hp_y + hp_height);
	glVertex2f(hp_x, hp_y + hp_height);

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
	if (mDebuffTime <= DEBBUF_TIME/3)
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
	sprintf(buf, "%d:%d%d",mMin,mSec2,mSec1);
	//文字列の描画
	mFont.Draw(120, 580, 8, 16, buf);
	//EnemyCountの表示
	// //文字列の設定
	sprintf(buf, "--MISSION--");
	//文字列の描画
	mFont.Draw(20, 530, 7, 14, buf);
	//文字列の設定
	sprintf(buf," ENEMY %d/%d", mEnemy,MAX_ENEMYCOUNT);
	//文字列の描画
	mFont.Draw(20,500, 6, 12, buf);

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
