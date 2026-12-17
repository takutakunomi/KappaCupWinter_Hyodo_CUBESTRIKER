// 【ファイルの役割】ヨゾラオウ(4面のボス)
//   できること:夜空でゆっくり漂う動き・HPに合わせた弾の切りかえ(流れ星→星のかけら→月のかけら→目の光)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "Moongazer.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/moonlitstarrysky/moongazer/moongazer.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 2400;
	const int SCORE = 5500;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[Moongazer::STEP_COUNT] =
	{
		{ enBullet_GazerMeteor, enPattern_Fan, 1.0f, 650.0f,  3, 20.0f },   // 1段階目: 流れ星(針弾・高速・扇状3way)
		{ enBullet_GazerStar, enPattern_Ring, 1.5f, 350.0f,  5, 30.0f },   // 2段階目: 星のかけら(星弾・全方位5way)
		{ enBullet_GazerMoon, enPattern_Ring, 1.8f, 330.0f,  8, 40.0f },   // 3段階目: 月のかけら(鱗弾・全方位8way)
		{ enBullet_GazerEye, enPattern_Aimed, 0.8f, 450.0f,  1, 0.0f },   // 4段階目: 目の光(中玉・自機狙い)
	};

	// ---- 動き ----
	const float DRIFT_WIDTH = 200.0f;   // 左右に漂う幅
	const float DRIFT_PERIOD = 8.0f;    // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 30.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 5.0f;      // 上下に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

Moongazer::Moongazer()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* Moongazer::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider Moongazer::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* Moongazer::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void Moongazer::OnUpdate()
{
	float time = GetElapsedTime();
	position = startPosition + Vector3(sinf(time / DRIFT_PERIOD * TWO_PI) * DRIFT_WIDTH, sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void Moongazer::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
