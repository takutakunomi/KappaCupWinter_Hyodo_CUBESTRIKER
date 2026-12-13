#include "stdafx.h"
#include "Cumulus.h"
#include "SePlayer.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/seaofclouds/cumulus/cumulus.tkm";
	const float SIDE_LENGTH = 450.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1500;
	const int SCORE = 5000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に撃ち始める) ----
	const ShotSetting SHOT_SETTINGS[Cumulus::STEP_COUNT] =
	{
		{ enBullet_Cheek,      enPattern_Aimed,  1.0f, 500.0f,  1,  0.0f },   // 1段階目から: ほっぺの玉(自機狙い)
		{ enBullet_Bolt,       enPattern_Fan,    1.5f, 450.0f,  5, 15.0f },   // 2段階目から: いなずま(扇状5way)
		{ enBullet_Drop,       enPattern_Spread, 1.2f, 350.0f, 15, 50.0f },   // 3段階目から: しずく(ばらまき)
		{ enBullet_Cloud,      enPattern_Aimed,  2.5f, 400.0f,  1,  0.0f },   // 4段階目から: 雲(自機狙い)
	    { enBullet_Storm,      enPattern_Fan,    1.2f, 400.0f,  7, 12.0f },   // 5段階目から: あらしの雲(扇状7way)
	};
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

// 倒されたとき、大きな撃破の音を鳴らす(爆発の演出を作るときは、ここから出す)
void Cumulus::OnDefeated()
{
	SePlayer::Play(enSe_BossDefeat);
}