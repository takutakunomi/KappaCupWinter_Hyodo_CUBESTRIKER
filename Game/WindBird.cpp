// 【ファイルの役割】カゼトリ(1面の中ボス)
//   できること:左右に飛ぶ・8秒ごとの急降下・HPに合わせた弾の切りかえ(風→羽根→ひよこ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "WindBird.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/seaofclouds/windbird/windbird.tkm";
	const float SIDE_LENGTH = 300.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 400;
	const int SCORE = 1000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[WindBird::STEP_COUNT] =
	{
		{ enBullet_Wind,     enPattern_Aimed,   1.0f, 500.0f,  1,  0.0f },   // 1段階目: 風(中玉・自機狙い)
		{ enBullet_Feather,  enPattern_Fan,     1.5f, 450.0f,  3, 20.0f },   // 2段階目: 羽根(米弾・扇状3way)
		{ enBullet_Chick,    enPattern_Spread,  1.2f, 350.0f, 12, 60.0f },   // 3段階目: ひよこ(小玉・ばらまき)
	};

	// ---- 動き:風を切って左右に飛び、ときどき急降下 ----
	const float SWAY_WIDTH = 350.0f;    // 左右に飛ぶ幅
	const float SWAY_PERIOD = 4.0f;     // 左右に1往復する時間(秒)
	const float DIVE_CYCLE = 8.0f;      // 急降下をくり返す間隔(秒)
	const float DIVE_START = 6.0f;      // 間隔の中で、急降下を始める時間(秒)
	const float DIVE_TIME = 1.6f;       // 急降下して戻るまでの時間(秒)
	const float DIVE_DEPTH = 180.0f;    // 急降下で下がる深さ
	const float PI = 3.14159265f;
}

WindBird::WindBird()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* WindBird::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider WindBird::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* WindBird::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 動いてから、弾を撃つ(弾は、動いたあとの位置から撃ち出す)
void WindBird::OnUpdate()
{
	Move();
	BossBase::OnUpdate();
}

// 左右に飛びつづけ、ときどき、下へ急降下してから戻る
void WindBird::Move()
{
	float time = GetElapsedTime();

	// 左右:出現位置を中心に、sin で往復する
	float x = sinf(time / SWAY_PERIOD * 2.0f * PI) * SWAY_WIDTH;

	// 急降下:くり返しの中の、決めた時間だけ、下がって戻る(半円の山を逆さにした形)
	float timeInCycle = fmodf(time, DIVE_CYCLE);
	float y = 0.0f;
	if (timeInCycle >= DIVE_START && timeInCycle < DIVE_START + DIVE_TIME)
	{
		float rate = (timeInCycle - DIVE_START) / DIVE_TIME;   // 0 → 1
		y = -DIVE_DEPTH * sinf(rate * PI);
	}

	position = startPosition + Vector3(x, y, 0.0f);
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void WindBird::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}