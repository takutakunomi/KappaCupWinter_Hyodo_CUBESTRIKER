// 【ファイルの役割】ライゴウ(3面のボス)
//   できること:左右へ瞬間移動する動き・HPに合わせた弾の切りかえ(いなずま→雷雲のかけら→大雨→雷の玉)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "ThunderDrum.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/stormclouds/thunderdrum/thunderdrum.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 2100;
	const int SCORE = 5000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[ThunderDrum::STEP_COUNT] =
	{
		{ enBullet_ThunderBolt, enPattern_Fan, 1.0f, 700.0f,  3, 12.0f },   // 1段階目: いなずま(針弾・高速・扇状3way)
		{ enBullet_ThunderCloud, enPattern_Aimed, 0.8f, 450.0f,  1, 0.0f },   // 2段階目: 雷雲のかけら(中玉・自機狙い)
		{ enBullet_ThunderRain, enPattern_Fan, 1.0f, 450.0f,  3, 20.0f },   // 3段階目: 大雨(米弾・扇状3way)
		{ enBullet_ThunderOrb, enPattern_Spread, 1.6f, 250.0f,  4, 60.0f },   // 4段階目: 雷の玉(大玉・ゆっくり)
	};

	// ---- 動き ----
	const float TELEPORT_TIME = 6.0f;   // 瞬間移動する間隔(秒)
	const float POSITIONS_X[] = { 0.0f, -300.0f, 300.0f, 0.0f };   // 順番に移動する、横の位置
	const int POSITION_COUNT = sizeof(POSITIONS_X) / sizeof(POSITIONS_X[0]);
}

ThunderDrum::ThunderDrum()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* ThunderDrum::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider ThunderDrum::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* ThunderDrum::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void ThunderDrum::OnUpdate()
{
	int step = static_cast<int>(GetElapsedTime() / TELEPORT_TIME);
	position = startPosition + Vector3(POSITIONS_X[step % POSITION_COUNT], 0.0f, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void ThunderDrum::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
