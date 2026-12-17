// 【ファイルの役割】ツキネコ(4面の中ボス)
//   できること:左右へ素早くジャンプする動き・HPに合わせた弾の切りかえ(ねこの爪→小さな月→肉球)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "MoonCat.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/moonlitstarrysky/mooncat/mooncat.tkm";
	const float SIDE_LENGTH = 330.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 900;
	const int SCORE = 2000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[MoonCat::STEP_COUNT] =
	{
		{ enBullet_CatClaw, enPattern_Fan, 1.2f, 450.0f,  3, 15.0f },   // 1段階目: ねこの爪(米弾・扇状3way)
		{ enBullet_CatMoon, enPattern_Spread, 1.8f, 220.0f,  4, 40.0f },   // 2段階目: 小さな月(大玉・ゆっくり)
		{ enBullet_CatPaw, enPattern_Aimed, 1.0f, 400.0f,  1, 0.0f },   // 3段階目: 肉球(中玉・自機狙い)
	};

	// ---- 動き ----
	const float HOP_PERIOD = 2.0f;      // 「ジャンプ→止まる」の1回の長さ(秒)
	const float HOP_TIME = 0.6f;        // そのうち、空中にいる時間(秒)
	const float HOP_HEIGHT = 60.0f;     // ジャンプの高さ
	const float POSITIONS_X[] = { 300.0f, -300.0f, 0.0f };   // 順番に移動する、横の位置
	const int POSITION_COUNT = sizeof(POSITIONS_X) / sizeof(POSITIONS_X[0]);
	const float PI = 3.14159265f;
}

MoonCat::MoonCat()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* MoonCat::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider MoonCat::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* MoonCat::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void MoonCat::OnUpdate()
{
	float time = GetElapsedTime();
	int step = static_cast<int>(time / HOP_PERIOD);
	float timeInStep = time - step * HOP_PERIOD;

	float progress = min(timeInStep / HOP_TIME, 1.0f);
	float smooth = progress * progress * (3.0f - 2.0f * progress);

	// 前のジャンプの着地点から、今回の着地点へ(最初は、出現位置から)
	float fromX = (step == 0) ? 0.0f : POSITIONS_X[(step - 1) % POSITION_COUNT];
	float toX = POSITIONS_X[step % POSITION_COUNT];
	float offsetX = fromX + (toX - fromX) * smooth;

	position = startPosition + Vector3(offsetX, sinf(progress * PI) * HOP_HEIGHT, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void MoonCat::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
