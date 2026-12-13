#include "stdafx.h"
#include "FauxOni.h"
#include "SePlayer.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/seaofclouds/fauxoni/fauxoni.tkm";   // 実際のパスに変更
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1500;
	const int SCORE = 5000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に撃ち始める) ----
	const ShotSetting SHOT_SETTINGS[FauxOni::STEP_COUNT] =
	{
		{ enBullet_FakeMedium, enPattern_Aimed,  1.0f, 500.0f,  1,  0.0f },   // 1段階目から: 中玉(自機狙い)
		{ enBullet_FakeRice,   enPattern_Fan,    1.5f, 450.0f,  5, 15.0f },   // 2段階目から: 米玉(扇状5way)
		{ enBullet_FakeSmall,  enPattern_Spread, 1.2f, 350.0f, 15, 50.0f },   // 3段階目から: 小玉(ばらまき)
		{ enBullet_FakeLarge,  enPattern_Aimed,  2.5f, 400.0f,  1,  0.0f },   // 4段階目から: 大玉(自機狙い)
	};
}

FauxOni::FauxOni()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* FauxOni::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider FauxOni::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* FauxOni::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 倒されたとき、大きな撃破の音を鳴らす(爆発の演出を作るときは、ここから出す)
void FauxOni::OnDefeated()
{
	SePlayer::Play(enSe_BossDefeat);
}