// 【ファイルの役割】2面「夕焼けの空」の進行
//   できること:2面の出現の表(ランタン・トンボ・カカシ → ユウクジラ → ユウヒオウ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Lantern・Dragonfly・Scarecrow・DuskWhale・SunsetSol を作る
#include "stdafx.h"
#include "Sunsetsky.h"
#include "Lantern.h"
#include "Dragonfly.h"
#include "Scarecrow.h"
#include "DuskWhale.h"
#include "SunsetSol.h"

namespace
{
	const float MIDBOSS_X = 0.0f;       // 中ボスの出現位置
	const float MIDBOSS_Y = 60.0f;
	const float BOSS_X = 0.0f;          // ボスの出現位置(空高くにいる)
	const float BOSS_Y = 120.0f;

	// ---- 出現の予定(設計書どおり。ステージ開始からの時間) ----
	// 書き方: { 時間, 敵の種類(A:ランタン B:トンボ C:カカシ), 隊列, 数 }
	const SpawnData BEFORE_MIDBOSS[] =
	{
		{ 2.0f, enZako_A, enFormation_Line, 5 },
		{ 8.0f, enZako_B, enFormation_V, 5 },
		{ 14.0f, enZako_C, enFormation_Random, 6 },
		{ 20.0f, enZako_A, enFormation_Pincer, 6 },
	};

	// 中ボスを倒したあとの予定(時間は、ステージ開始からの時間。中ボスが出た時間から続く)
	const SpawnData AFTER_MIDBOSS[] =
	{
		{ 34.0f, enZako_B, enFormation_Line, 6 },
		{ 40.0f, enZako_C, enFormation_V, 5 },
		{ 46.0f, enZako_A, enFormation_Random, 6 },
	};

	// 表の数(配列全体の大きさ ÷ 1件の大きさ)
	const int BEFORE_MIDBOSS_COUNT = sizeof(BEFORE_MIDBOSS) / sizeof(BEFORE_MIDBOSS[0]);
	const int AFTER_MIDBOSS_COUNT = sizeof(AFTER_MIDBOSS) / sizeof(AFTER_MIDBOSS[0]);

	// ---- 面の表 ----
	// 面の始まりの演出の絵(Stage2_Label・Stage2_Name)は、まだないので、演出は出さない。絵ができたら、ここを書きかえるだけでよい
	const StageInfo STAGE_INFO =
	{
		"Assets/sprite/ingame/stageintro/Stage2_Label.DDS",   // 「STAGE 2」と左右のライン
		"Assets/sprite/ingame/stageintro/Stage2_Name.DDS",    // 面の名前(夕焼けの空)
		{
			"Assets/music/bgm/ingame/sunsetsky/sunsetsky.wav",    // 道中
			"Assets/music/bgm/ingame/sunsetsky/yuukujira.wav",    // 中ボス
			"Assets/music/bgm/ingame/sunsetsky/yuuhiou.wav",        // ボス
		},
		28.0f,   // 中ボスが出る時間
		54.0f,   // ボスが出る時間
		BEFORE_MIDBOSS, BEFORE_MIDBOSS_COUNT,
		AFTER_MIDBOSS, AFTER_MIDBOSS_COUNT,
	};
}

const StageInfo& Sunsetsky::GetInfo() const
{
	return STAGE_INFO;
}

// 雑魚を1体作って、指定の位置に置く
Enemy* Sunsetsky::CreateZako(EnZako kind, float x, float y)
{
	Enemy* enemy = nullptr;

	switch (kind)
	{
	case enZako_A:
		enemy = NewGO<Lantern>(0, "enemy");
		break;
	case enZako_B:
		enemy = NewGO<Dragonfly>(0, "enemy");
		break;
	case enZako_C:
		enemy = NewGO<Scarecrow>(0, "enemy");
		break;
	}

	if (enemy != nullptr)
	{
		enemy->SetPosition(CalcEnemyPosition(x, y));
	}
	return enemy;
}

// 中ボス「ユウクジラ」を作る(名前を "enemy" にすると、プレイヤーの弾が当たる)
Enemy* Sunsetsky::CreateMidBoss()
{
	Enemy* enemy = NewGO<DuskWhale>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(MIDBOSS_X, MIDBOSS_Y));
	return enemy;
}

// ボス「ユウヒオウ」を作る
Enemy* Sunsetsky::CreateBoss()
{
	Enemy* enemy = NewGO<SunsetSol>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(BOSS_X, BOSS_Y));
	return enemy;
}