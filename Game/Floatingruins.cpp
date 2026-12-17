// 【ファイルの役割】5面「浮かぶ遺跡」の進行
//   できること:5面の出現の表(コケダマ・ツボ・ヤモリ → ギンキシ → イセキモリ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Mossball・Pot・Gecko・SilverKnight・RuinWarden を作る
#include "stdafx.h"
#include "Floatingruins.h"
#include "Mossball.h"
#include "Pot.h"
#include "Gecko.h"
#include "SilverKnight.h"
#include "RuinWarden.h"

namespace
{
	const float MIDBOSS_X = 0.0f;       // 中ボスの出現位置
	const float MIDBOSS_Y = 60.0f;
	const float BOSS_X = 0.0f;          // ボスの出現位置
	const float BOSS_Y = 60.0f;

	// ---- 出現の予定(設計書どおり。ステージ開始からの時間) ----
	// 書き方: { 時間, 敵の種類(A:コケダマ B:ツボ C:ヤモリ), 隊列, 数 }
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
	// 面の始まりの演出の絵(Stage5_Label・Stage5_Name)と、5面だけの曲は、まだないので、
	// 演出は出さず、曲はほかの面のものを流す。絵や曲ができたら、ここを書きかえるだけでよい
	const StageInfo STAGE_INFO =
	{
		"Assets/sprite/ingame/stageintro/Stage5_Label.DDS",   // 「STAGE 5」と左右のライン
		"Assets/sprite/ingame/stageintro/Stage5_Name.DDS",    // 面の名前(浮かぶ遺跡)
		{
			"Assets/music/bgm/ingame/floatingruins/floatingruins.wav",    // 道中
			"Assets/music/bgm/ingame/floatingruins/ginkishi.wav",    // 中ボス
			"Assets/music/bgm/ingame/floatingruins/isekimori.wav",    // ボス
		},
		28.0f,   // 中ボスが出る時間
		54.0f,   // ボスが出る時間
		BEFORE_MIDBOSS, BEFORE_MIDBOSS_COUNT,
		AFTER_MIDBOSS, AFTER_MIDBOSS_COUNT,
	};
}

const StageInfo& Floatingruins::GetInfo() const
{
	return STAGE_INFO;
}

// 雑魚を1体作って、指定の位置に置く
Enemy* Floatingruins::CreateZako(EnZako kind, float x, float y)
{
	Enemy* enemy = nullptr;

	switch (kind)
	{
	case enZako_A:
		enemy = NewGO<Mossball>(0, "enemy");
		break;
	case enZako_B:
		enemy = NewGO<Pot>(0, "enemy");
		break;
	case enZako_C:
		enemy = NewGO<Gecko>(0, "enemy");
		break;
	}

	if (enemy != nullptr)
	{
		enemy->SetPosition(CalcEnemyPosition(x, y));
	}
	return enemy;
}

// 中ボス「ギンキシ」を作る(名前を "enemy" にすると、プレイヤーの弾が当たる)
Enemy* Floatingruins::CreateMidBoss()
{
	Enemy* enemy = NewGO<SilverKnight>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(MIDBOSS_X, MIDBOSS_Y));
	return enemy;
}

// ボス「イセキモリ」を作る
Enemy* Floatingruins::CreateBoss()
{
	Enemy* enemy = NewGO<RuinWarden>(0, "enemy");
	enemy->SetPosition(CalcEnemyPosition(BOSS_X, BOSS_Y));
	return enemy;
}
