// 【ファイルの役割】1面「昼の雲海」の進行
//   できること:1面の出現の表(ニジダマ・フウセン・タンポポ → カゼトリ → ワタグモ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Rainbow・Balloon・Dandelion・WindBird・Cumulus を作る
#include "stdafx.h"
#include "Seaofclouds.h"
#include "Rainbow.h"
#include "Balloon.h"
#include "Dandelion.h"
#include "WindBird.h"
#include "Cumulus.h"

namespace
{
	const float MIDBOSS_X = 0.0f;       // 中ボスの出現位置
	const float MIDBOSS_Y = 60.0f;
	const float BOSS_X = 0.0f;          // ボスの出現位置
	const float BOSS_Y = 60.0f;
	const float BALLOON_START_DOWN = 250.0f;   // フウセンは上へ浮かぶので、ほかより下から出す

	// ---- 出現の予定(設計書どおり。ステージ開始からの時間) ----
	// 書き方: { 時間, 敵の種類(A:ニジダマ B:フウセン C:タンポポ), 隊列, 数 }
	const SpawnData BEFORE_MIDBOSS[] =
	{
		{ 3.0f, enZako_A, enFormation_Line,   4 },
		{ 10.0f, enZako_B, enFormation_V,      4 },
		{ 20.0f, enZako_C, enFormation_Random, 5 },
		{ 30.0f, enZako_A, enFormation_Pincer, 5 },
	};

	// 中ボスを倒したあとの予定(時間は、中ボスが出た時間からの続き)
	const SpawnData AFTER_MIDBOSS[] =
	{
		{ 55.0f, enZako_B, enFormation_Line,   5 },
		{ 62.0f, enZako_C, enFormation_V,      4 },
		{ 72.0f, enZako_A, enFormation_Random, 6 },
	};

	// 表の数(配列全体の大きさ ÷ 1件の大きさ)
	const int BEFORE_MIDBOSS_COUNT = sizeof(BEFORE_MIDBOSS) / sizeof(BEFORE_MIDBOSS[0]);
	const int AFTER_MIDBOSS_COUNT = sizeof(AFTER_MIDBOSS) / sizeof(AFTER_MIDBOSS[0]);

	// ---- 面の表 ----
	const StageInfo STAGE_INFO =
	{
		"Assets/sprite/ingame/stageintro/Stage1_Label.DDS",   // 「STAGE 1」と左右のライン
		"Assets/sprite/ingame/stageintro/Stage1_Name.DDS",    // 面の名前(昼の雲海)
		{
			"Assets/music/bgm/ingame/seaofclouds/seaofclouds.wav",    // 道中
			"Assets/music/bgm/ingame/seaofclouds/purplebaron.wav",    // 中ボス
			"Assets/music/bgm/ingame/seaofclouds/fauxoni.wav",        // ボス
		},
		40.0f,   // 中ボスが出る時間
		80.0f,   // ボスが出る時間
		BEFORE_MIDBOSS, BEFORE_MIDBOSS_COUNT,
		AFTER_MIDBOSS, AFTER_MIDBOSS_COUNT,
	};
}

const StageInfo& Seaofclouds::GetInfo() const
{
	return STAGE_INFO;
}

// 雑魚を1体作って、指定の位置に置く
Enemy* Seaofclouds::CreateZako(EnZako kind, float x, float y)
{
	Enemy* enemy = nullptr;

	switch (kind)
	{
	case enZako_A:
		enemy = NewGO<Rainbow>(0, "enemy");
		break;
	case enZako_B:
		enemy = NewGO<Balloon>(0, "enemy");
		y -= BALLOON_START_DOWN;
		break;
	case enZako_C:
		enemy = NewGO<Dandelion>(0, "enemy");
		break;
	}

	if (enemy != nullptr)
	{
		enemy->SetPosition(CalcEnemyPosition(x, y));
	}
	return enemy;
}

// 中ボス「カゼトリ」を作る(名前を "enemy" にすると、プレイヤーの弾が当たる)
Enemy* Seaofclouds::CreateMidBoss()
{
	Enemy* enemy = NewGO<WindBird>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(MIDBOSS_X, MIDBOSS_Y));
	return enemy;
}

// ボス「ワタグモ」を作る
Enemy* Seaofclouds::CreateBoss()
{
	Enemy* enemy = NewGO<Cumulus>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(BOSS_X, BOSS_Y));
	return enemy;
}