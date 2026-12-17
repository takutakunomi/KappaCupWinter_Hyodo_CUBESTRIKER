// 【ファイルの役割】アラシクラゲ(3面の中ボス)
//   できること:ふわふわ浮かぶ動き・HPに合わせた弾の切りかえ(触手のかけら→いなずまのしずく→電気のあわ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "StormJelly.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/stormclouds/stormjelly/stormjelly.tkm";
	const float SIDE_LENGTH = 320.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 700;
	const int SCORE = 1500;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[StormJelly::STEP_COUNT] =
	{
		{ enBullet_JellyTentacle, enPattern_Double, 1.6f, 450.0f,  1, 0.0f },   // 1段階目: 触手のかけら(苦無・自機狙いの2連続)
		{ enBullet_JellyDrop, enPattern_Fan, 1.2f, 400.0f,  3, 15.0f },   // 2段階目: いなずまのしずく(米弾・扇状3way)
		{ enBullet_JellyBubble, enPattern_Spread, 1.8f, 220.0f,  5, 40.0f },   // 3段階目: 電気のあわ(大玉・ゆっくり)
	};

	// ---- 動き ----
	const float FLOAT_WIDTH = 60.0f;    // 左右に浮かぶ幅
	const float FLOAT_PERIOD = 5.0f;    // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 25.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 3.0f;      // 上下に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

StormJelly::StormJelly()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* StormJelly::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider StormJelly::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* StormJelly::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void StormJelly::OnUpdate()
{
	float time = GetElapsedTime();
	position = startPosition + Vector3(sinf(time / FLOAT_PERIOD * TWO_PI) * FLOAT_WIDTH, sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void StormJelly::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
