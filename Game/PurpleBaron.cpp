#include "stdafx.h"
#include "PurpleBaron.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/seaofclouds/purplebaron/purplebaron.tkm";
	const float SIDE_LENGTH = 300.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 400;
	const int SCORE = 1000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に撃ち始める) ----
	const ShotSetting SHOT_SETTINGS[PurpleBaron::STEP_COUNT] =
	{
		{ enBullet_PurpleMedium, enPattern_Aimed,  1.0f, 500.0f,  1,  0.0f },   // 1段階目から: 中玉(自機狙い)
		{ enBullet_PurpleRice,   enPattern_Fan,    1.5f, 450.0f,  5, 15.0f },   // 2段階目から: 米玉(扇状5way)
		{ enBullet_PurpleSmall,  enPattern_Spread, 1.2f, 350.0f, 15, 50.0f },   // 3段階目から: 小玉(ばらまき)
	};
}

PurpleBaron::PurpleBaron()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* PurpleBaron::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider PurpleBaron::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* PurpleBaron::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void PurpleBaron::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}