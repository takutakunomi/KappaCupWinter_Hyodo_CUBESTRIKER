// 【ファイルの役割】イセキモリ(5面のボス)
//   できること:遺跡の上でゆっくり動く・HPに合わせた弾の切りかえ(石つぶて→遺跡のかけら→石板の光→こけの粒)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "RuinWarden.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/floatingruins/ruinwarden/ruinwarden.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 2700;
	const int SCORE = 6000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[RuinWarden::STEP_COUNT] =
	{
		{ enBullet_RuinChunk, enPattern_Aimed, 0.9f, 420.0f,  1, 0.0f },   // 1段階目: 石つぶて(中玉・自機狙い)
		{ enBullet_RuinPebble, enPattern_Ring, 1.6f, 330.0f,  8, 40.0f },   // 2段階目: 遺跡のかけら(鱗弾・全方位8way)
		{ enBullet_RuinSlate, enPattern_Laser, 3.0f, 1100.0f,  1, 0.0f },   // 3段階目: 石板の光(レーザー)
		{ enBullet_RuinMoss, enPattern_Spread, 0.8f, 380.0f,  8, 70.0f },   // 4段階目: こけの粒(小玉・ばらまき)
	};

	// ---- 動き ----
	const float SWAY_WIDTH = 120.0f;    // 左右にゆれる幅
	const float SWAY_PERIOD = 9.0f;     // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 20.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 6.0f;      // 上下に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

RuinWarden::RuinWarden()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* RuinWarden::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider RuinWarden::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* RuinWarden::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void RuinWarden::OnUpdate()
{
	float time = GetElapsedTime();
	position = startPosition + Vector3(sinf(time / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH, sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void RuinWarden::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
