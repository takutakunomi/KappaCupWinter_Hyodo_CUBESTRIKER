// 【ファイルの役割】ユウヒオウ(2面のボス)
//   できること:空高くで、ゆっくり円を描いて左右に動く・HPを4等分した弾の切りかえ(夕日の火の玉→日光の線→夕焼けの羽→火のかけら)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "SunsetSol.h"
#include "SePlayer.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/sunsetsky/sunsetsol/sunsetsol.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1800;
	const int SCORE = 5000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[SunsetSol::STEP_COUNT] =
	{
		{ enBullet_SunFire,     enPattern_Aimed,   2.5f, 250.0f,  1,  0.0f },   // 1段階目: 夕日の火の玉(大玉・ゆっくり)
		{ enBullet_SunRay,      enPattern_Aimed,   0.9f, 900.0f,  1,  0.0f },   // 2段階目: 日光の線(針弾・直線高速)
		{ enBullet_SunFeather,  enPattern_Fan,     1.5f, 450.0f,  3, 20.0f },   // 3段階目: 夕焼けの羽(米弾・扇状3way)
		{ enBullet_Ember,       enPattern_Spread,  1.2f, 350.0f, 12, 60.0f },   // 4段階目: 火のかけら(小玉・ばらまき)
	};

	// ---- 動き:空高くで、ゆっくり円(横長のだ円)を描く ----
	const float CIRCLE_WIDTH = 250.0f;    // 左右の幅
	const float CIRCLE_HEIGHT = 50.0f;    // 上下の幅
	const float CIRCLE_PERIOD = 10.0f;    // 1周する時間(秒)
	const float PI = 3.14159265f;
}

SunsetSol::SunsetSol()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* SunsetSol::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider SunsetSol::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* SunsetSol::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// ゆっくり円を描いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void SunsetSol::OnUpdate()
{
	Move();
	BossBase::OnUpdate();
}

// 出現した位置を、円の一番下にして、だ円をゆっくり回る
void SunsetSol::Move()
{
	float angle = GetElapsedTime() / CIRCLE_PERIOD * 2.0f * PI;
	float x = sinf(angle) * CIRCLE_WIDTH;
	float y = (1.0f - cosf(angle)) * 0.5f * CIRCLE_HEIGHT;   // 0 → 上 → 0 をくり返す
	position = startPosition + Vector3(x, y, 0.0f);
}

// 倒されたとき、その場所で、中ボスと同じ爆発の演出を出す(音もいっしょに鳴る)
void SunsetSol::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}