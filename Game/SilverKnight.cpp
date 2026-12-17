// 【ファイルの役割】ギンキシ(5面の中ボス)
//   できること:ゆっくり手前へ進んでくる動き・HPに合わせた弾の切りかえ(剣の波→盾のかけら→銀のつぶ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "SilverKnight.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/floatingruins/silverknight/silverknight.tkm";
	const float SIDE_LENGTH = 340.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 1100;
	const int SCORE = 2500;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[SilverKnight::STEP_COUNT] =
	{
		{ enBullet_KnightWave, enPattern_Fan, 1.0f, 650.0f,  3, 15.0f },   // 1段階目: 剣の波(針弾・高速・扇状3way)
		{ enBullet_KnightShield, enPattern_Ring, 1.5f, 350.0f,  8, 40.0f },   // 2段階目: 盾のかけら(鱗弾・全方位8way)
		{ enBullet_KnightBead, enPattern_Spread, 1.0f, 400.0f,  8, 60.0f },   // 3段階目: 銀のつぶ(小玉・ばらまき)
	};

	// ---- 動き ----
	const float ADVANCE_SPEED = 15.0f;  // 手前へ進む速さ
	const float ADVANCE_MAX = 300.0f;   // 手前へ進む距離の最大(これ以上は近づかない)
	const float SWAY_WIDTH = 80.0f;     // 左右にゆれる幅
	const float SWAY_PERIOD = 7.0f;     // 左右に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

SilverKnight::SilverKnight()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* SilverKnight::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider SilverKnight::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* SilverKnight::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void SilverKnight::OnUpdate()
{
	float time = GetElapsedTime();
	float advance = min(time * ADVANCE_SPEED, ADVANCE_MAX);
	position = startPosition + Vector3(sinf(time / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH, 0.0f, -advance);

	BossBase::OnUpdate();
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void SilverKnight::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}
