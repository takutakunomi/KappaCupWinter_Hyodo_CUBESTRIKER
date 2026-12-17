// 【ファイルの役割】3面「あらしの雲」の進行
//   できること:3面の出現の表(テルテル・ナマズ・カエル → アラシクラゲ → ライゴウ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Teruteru・Catfish・Frog・StormJelly・ThunderDrum を作る
#include "stdafx.h"
#include "Stormclouds.h"
#include "Teruteru.h"
#include "Catfish.h"
#include "Frog.h"
#include "StormJelly.h"
#include "ThunderDrum.h"

namespace
{
	const float MIDBOSS_X = 0.0f;       // 中ボスの出現位置
	const float MIDBOSS_Y = 60.0f;
	const float BOSS_X = 0.0f;          // ボスの出現位置
	const float BOSS_Y = 60.0f;

	// ---- 出現の予定(設計書どおり。ステージ開始からの時間) ----
	// 書き方: { 時間, 敵の種類(A:テルテル B:ナマズ C:カエル), 隊列, 数 }
	const SpawnData BEFORE_MIDBOSS[] =
	{
		{ 2.0f, enZako_A, enFormation_Line, 6 },
		{ 8.0f, enZako_B, enFormation_V, 6 },
		{ 14.0f, enZako_C, enFormation_Random, 6 },
		{ 20.0f, enZako_A, enFormation_Pincer, 6 },
	};

	// 中ボスを倒したあとの予定(時間は、ステージ開始からの時間。中ボスが出た時間から続く)
	const SpawnData AFTER_MIDBOSS[] =
	{
		{ 34.0f, enZako_B, enFormation_Line, 6 },
		{ 40.0f, enZako_C, enFormation_V, 6 },
		{ 46.0f, enZako_A, enFormation_Random, 6 },
	};

	// 表の数(配列全体の大きさ ÷ 1件の大きさ)
	const int BEFORE_MIDBOSS_COUNT = sizeof(BEFORE_MIDBOSS) / sizeof(BEFORE_MIDBOSS[0]);
	const int AFTER_MIDBOSS_COUNT = sizeof(AFTER_MIDBOSS) / sizeof(AFTER_MIDBOSS[0]);

	// ---- 面の表 ----
	// 面の始まりの演出の絵(Stage3_Label・Stage3_Name)と、3面だけの曲は、まだないので、
	// 演出は出さず、曲はほかの面のものを流す。絵や曲ができたら、ここを書きかえるだけでよい
	const StageInfo STAGE_INFO =
	{
		"Assets/sprite/ingame/stageintro/Stage3_Label.DDS",   // 「STAGE 3」と左右のライン
		"Assets/sprite/ingame/stageintro/Stage3_Name.DDS",    // 面の名前(あらしの雲)
		{
			"Assets/music/bgm/ingame/stormclouds/stormclouds.wav",    // 道中
			"Assets/music/bgm/ingame/stormclouds/arashikurage.wav",    // 中ボス
			"Assets/music/bgm/ingame/stormclouds/raigou.wav",    // ボス
		},
		28.0f,   // 中ボスが出る時間
		54.0f,   // ボスが出る時間
		BEFORE_MIDBOSS, BEFORE_MIDBOSS_COUNT,
		AFTER_MIDBOSS, AFTER_MIDBOSS_COUNT,
	};
}

const StageInfo& Stormclouds::GetInfo() const
{
	return STAGE_INFO;
}

// 雑魚を1体作って、指定の位置に置く
Enemy* Stormclouds::CreateZako(EnZako kind, float x, float y)
{
	Enemy* enemy = nullptr;

	switch (kind)
	{
	case enZako_A:
		enemy = NewGO<Teruteru>(0, "enemy");
		break;
	case enZako_B:
		enemy = NewGO<Catfish>(0, "enemy");
		break;
	case enZako_C:
		enemy = NewGO<Frog>(0, "enemy");
		break;
	}

	if (enemy != nullptr)
	{
		enemy->SetPosition(CalcEnemyPosition(x, y));
	}
	return enemy;
}

// 中ボス「アラシクラゲ」を作る(名前を "enemy" にすると、プレイヤーの弾が当たる)
Enemy* Stormclouds::CreateMidBoss()
{
	Enemy* enemy = NewGO<StormJelly>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(MIDBOSS_X, MIDBOSS_Y));
	return enemy;
}

// ボス「ライゴウ」を作る
Enemy* Stormclouds::CreateBoss()
{
	Enemy* enemy = NewGO<ThunderDrum>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(BOSS_X, BOSS_Y));
	return enemy;
}
