// 【ファイルの役割】ヤミコウモリ(6面の中ボス)
//   できること:左右へ素早く飛び回る動き・HPに合わせた弾の切りかえ(黒い羽→きば→超音波のわ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "BatBaron.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/crimsonsky/batbaron/batbaron.tkm";
	const float SIDE_LENGTH = 350.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1400;
	const int SCORE = 3000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[BatBaron::STEP_COUNT] =
	{
		{ enBullet_BatFeather, enPattern_Ring, 1.4f, 350.0f,  8, 40.0f },   // 1段階目: 黒い羽(米弾・全方位8way)
		{ enBullet_BatFang, enPattern_Aimed, 0.9f, 480.0f,  1, 0.0f },   // 2段階目: きば(ナイフ・自機狙い)
		{ enBullet_BatSonic, enPattern_Spread, 1.8f, 230.0f,  3, 30.0f },   // 3段階目: 超音波のわ(大玉・ゆっくり)
	};

	// ---- 動き ----
	const float FLY_WIDTH = 380.0f;     // 左右に飛ぶ幅
	const float FLY_PERIOD = 3.5f;      // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 40.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 1.8f;      // 上下に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

BatBaron::BatBaron()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* BatBaron::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider BatBaron::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* BatBaron::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void BatBaron::OnUpdate()
{
	float time = GetElapsedTime();
	position = startPosition + Vector3(sinf(time / FLY_PERIOD * TWO_PI) * FLY_WIDTH, sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT, 0.0f);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void BatBaron::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
