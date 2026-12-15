// 【ファイルの役割】ユウクジラ(2面の中ボス)
//   できること:ゆったり横へ泳いで止まる動き・止まっている間だけの射撃・HPに合わせた弾の切りかえ(しおふき→うろこ→ヒレ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "stdafx.h"
#include "DuskWhale.h"
#include "DefeatEffect.h"

namespace
{
	const char* MODEL_PATH = "Assets/modelData/enemy/sunsetsky/duskwhale/duskwhale.tkm";
	const float SIDE_LENGTH = 300.0f;   // 本体の一辺(当たり判定)
	const int MAX_HP = 550;
	const int SCORE = 1000;
	const float STAY_TIME = 9999.0f;    // 倒されるまで去らない

	// ---- 弾の撃ち方(1行が1種類。HPが減るごとに、上から順に切りかわる) ----
	const ShotSetting SHOT_SETTINGS[DuskWhale::STEP_COUNT] =
	{
		{ enBullet_WhaleSpout,  enPattern_Spread,  1.0f, 350.0f, 12, 60.0f },   // 1段階目: しおふき(小玉・ばらまき)
		{ enBullet_WhaleScale,  enPattern_Ring,    1.5f, 350.0f,  8, 45.0f },   // 2段階目: 夕焼けのうろこ(鱗弾・全方位8way)
		{ enBullet_WhaleFin,    enPattern_Fan,     1.2f, 450.0f,  3, 20.0f },   // 3段階目: 小さなヒレ(米弾・扇状3way)
	};

	// ---- 動き:ゆったり横へ泳いで、止まる(止まっている間だけ撃つ) ----
	const float SWIM_WIDTH = 350.0f;    // 左右に泳ぐ幅
	const float STEP_TIME = 6.0f;       // 「泳ぐ→止まる」の1回の長さ(秒)
	const float SWIM_TIME = 2.5f;       // そのうち、泳いでいる時間(秒)。残りは止まっている
	const float PI = 3.14159265f;
}

DuskWhale::DuskWhale()
{
	maxHp = MAX_HP;
	score = SCORE;
	lifeTime = STAY_TIME;
}

const char* DuskWhale::GetModelPath()
{
	return MODEL_PATH;
}

EnemyCollider DuskWhale::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

const ShotSetting* DuskWhale::GetShotSettings()
{
	return SHOT_SETTINGS;
}

// 泳いでから、弾を撃つ(弾は、泳いだあとの位置から撃ち出す)
void DuskWhale::OnUpdate()
{
	Move();
	BossBase::OnUpdate();
}

// 中央 → 右 → 中央 → 左 → 中央 …と、止まりながら、ゆったり泳ぐ
void DuskWhale::Move()
{
	float time = GetElapsedTime();
	int stepIndex = static_cast<int>(time / STEP_TIME);       // 何回目の「泳ぐ→止まる」か
	float timeInStep = time - stepIndex * STEP_TIME;

	// 泳いでいる間は 0 → 1 へなめらかに進む(なめらか = 始めと終わりが、ゆっくり)
	float progress = min(timeInStep / SWIM_TIME, 1.0f);
	float smooth = progress * progress * (3.0f - 2.0f * progress);
	isStopped = (timeInStep >= SWIM_TIME);

	// 角度 0 → 90 → 180 → 270 → 360 度で、中央 → 右 → 中央 → 左 → 中央
	float angle = (stepIndex + smooth) * PI * 0.5f;
	position = startPosition + Vector3(sinf(angle) * SWIM_WIDTH, 0.0f, 0.0f);
}

// 倒されたとき、その場所で、中ボスの爆発の演出を出す
void DuskWhale::OnDefeated()
{
	DefeatEffect::Play(position, enEffect_MidBoss);
}