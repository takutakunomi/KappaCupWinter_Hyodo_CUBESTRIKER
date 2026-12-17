// 【ファイルの役割】ミツメ大王(6面のボス)
//   できること:その場でどっしり構えて、ときどき手前へ踏み出す動き・HPに合わせた弾の切りかえ(目玉ビーム→きば→黒いトゲ→まぶたのかけら)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "TriEyeKing.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/crimsonsky/trieyeking/trieyeking.tkm";
	const float SIDE_LENGTH = 500.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 4000;
	const int SCORE = 8000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[TriEyeKing::STEP_COUNT] =
	{
		{ enBullet_TriEyeBeam, enPattern_Laser, 2.5f, 1100.0f,  1, 0.0f },   // 1段階目: 目玉ビーム(レーザー)
		{ enBullet_BatFang, enPattern_Aimed, 0.8f, 500.0f,  1, 0.0f },   // 2段階目: きば(ナイフ・自機狙い)
		{ enBullet_TriEyeSpike, enPattern_Ring, 1.5f, 350.0f,  5, 35.0f },   // 3段階目: 黒いトゲ(小玉・全方位5way)
		{ enBullet_TriEyeLid, enPattern_Spread, 0.7f, 400.0f,  8, 70.0f },   // 4段階目: まぶたのかけら(小玉・ばらまき)
	};

	// ---- 動き ----
	const float CYCLE_TIME = 10.0f;     // 「踏み出す→戻る」の1回の長さ(秒)
	const float STEP_FORWARD = 150.0f;  // 手前へ踏み出す距離
	const float MOVE_TIME = 2.0f;       // 踏み出す(戻る)のにかかる時間(秒)
	const float HOLD_TIME = 3.0f;       // 踏み出したまま止まっている時間(秒)
}

TriEyeKing::TriEyeKing()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* TriEyeKing::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider TriEyeKing::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* TriEyeKing::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void TriEyeKing::OnUpdate()
{
	float time = GetElapsedTime();
	float timeInCycle = time - static_cast<int>(time / CYCLE_TIME) * CYCLE_TIME;

	// 0:いちばん奥 〜 1:いちばん手前。出る → とどまる → 戻る → 待つ
	float rate = 0.0f;
	if (timeInCycle < MOVE_TIME)
	{
		rate = timeInCycle / MOVE_TIME;
	}
	else if (timeInCycle < MOVE_TIME + HOLD_TIME)
	{
		rate = 1.0f;
	}
	else if (timeInCycle < MOVE_TIME * 2.0f + HOLD_TIME)
	{
		rate = 1.0f - (timeInCycle - MOVE_TIME - HOLD_TIME) / MOVE_TIME;
	}
	float smooth = rate * rate * (3.0f - 2.0f * rate);

	position = startPosition + Vector3(0.0f, 0.0f, -STEP_FORWARD * smooth);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void TriEyeKing::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
