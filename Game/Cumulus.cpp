// 【ファイルの役割】ワタグモ(1面のボス)
//   できること:ゆっくり左右に動く・HPを4等分した弾の切りかえ(雲→ほっぺ→しずく→いなずま)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "Cumulus.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/seaofclouds/cumulus/cumulus.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1500;
	const int SCORE = 5000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[Cumulus::STEP_COUNT] =
	{
		{ enBullet_Cloud,   enPattern_Aimed,   2.5f, 250.0f,  1,  0.0f },   // 1段階目: 雲(大玉・ゆっくり飛ぶ)
		{ enBullet_Cheek,   enPattern_Aimed,   1.0f, 500.0f,  1,  0.0f },   // 2段階目: ほっぺ(中玉・自機狙い)
		{ enBullet_Drop,    enPattern_Spread,  1.2f, 350.0f, 12, 60.0f },   // 3段階目: しずく(小玉・ばらまき)
		{ enBullet_Bolt,    enPattern_Fan,     1.5f, 450.0f,  3, 20.0f },   // 4段階目: いなずま(米弾・扇状3way)
	};

	// ---- 動き:ゆっくり左右に動く ----
	const float SWAY_WIDTH = 250.0f;    // 左右に動く幅
	const float SWAY_PERIOD = 8.0f;     // 左右に1往復する時間(秒)
	const float PI = 3.14159265f;
}

Cumulus::Cumulus()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* Cumulus::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider Cumulus::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* Cumulus::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// ゆっくり左右に動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void Cumulus::OnUpdate()
{
	float x = sinf(GetElapsedTime() / SWAY_PERIOD * 2.0f * PI) * SWAY_WIDTH;
	position = startPosition + Vector3(x, 0.0f, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void Cumulus::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}