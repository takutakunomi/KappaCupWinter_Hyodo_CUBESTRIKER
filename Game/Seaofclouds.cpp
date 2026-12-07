#include "stdafx.h"
#include "Seaofclouds.h"
#include "Game.h"
#include "Enemy.h"
#include "Orbspike.h"
#include "Grainspike.h"
#include "Pelletspike.h"
#include "PurpleBaron.h"
#include "FauxOni.h"
#include "BossHpBar.h"
#include "StageClear.h"
#include "EnemyBullet.h"

namespace
{
	const float ENEMY_Z = 1500.0f;      // 敵がいる奥行き(固定)

	const float MIDBOSS_TIME = 27.0f;   // 中ボスが出る時間(ステージ開始から)
	const float MIDBOSS_X = 0.0f;       // 中ボスの出現位置
	const float MIDBOSS_Y = 60.0f;

	const float BOSS_TIME = 30.0f;      // ボスが出る時間(中ボス撃破から)
	const float BOSS_X = 0.0f;          // ボスの出現位置
	const float BOSS_Y = 60.0f;

	// ---- BGM ----
	struct BgmInfo
	{
		int number;         // 音の登録番号(ほかの音と重ならない番号にする)
		const char* path;   // 曲のファイル
	};

	// EnBgm と同じ順番で書く(0:道中 1:ショット 2:被弾 3:ゲームオーバー 4:ゲームクリア 5:タイトル は、ほかで使用中)
	const BgmInfo BGM_INFO[enBgm_Count] =
	{
		{ 0, "Assets/music/bgm/ingame/seaofclouds/seaofclouds.wav" },   // 道中
		{ 6, "Assets/music/bgm/ingame/seaofclouds/purplebaron.wav" },   // 中ボス
		{ 7, "Assets/music/bgm/ingame/seaofclouds/fauxoni.wav" },       // ボス
	};
	const char* BGM_NAME = "bgm";                                 // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)

	// ---- 面の始まりの演出(画面の中央が原点、上がプラス) ----
	// 2枚とも同じ大きさで、同じ位置に重ねて置く(絵の中で、位置が決まっている)
	const char* INTRO_LABEL_PATH = "Assets/sprite/ingame/stageintro/Stage1_Label.DDS";   // 「STAGE 1」と左右のライン
	const char* INTRO_NAME_PATH = "Assets/sprite/ingame/stageintro/Stage1_Name.DDS";     // 面の名前(昼の雲海)

	const float INTRO_WIDTH = 1500.0f;
	const float INTRO_HEIGHT = 480.0f;
	const float INTRO_Y = 40.0f;                // 絵を置く高さ(上げると、文字が上へ行く)
	const float INTRO_SLIDE_DISTANCE = 300.0f;  // 面の名前が、右から何ピクセル手前で動き始めるか

	const float INTRO_LABEL_IN_TIME = 0.3f;     // 「STAGE 1」とラインが出きるまで(秒)
	const float INTRO_NAME_START = 0.3f;        // 面の名前が出始める時間
	const float INTRO_NAME_IN_TIME = 0.5f;      // 面の名前が出きるまで
	const float INTRO_HOLD_TIME = 2.0f;         // 全部出てから、見せる時間
	const float INTRO_FADE_OUT_TIME = 0.5f;     // 消えきるまで
	const float INTRO_FADE_OUT_START = INTRO_NAME_START + INTRO_NAME_IN_TIME + INTRO_HOLD_TIME;   // 消え始める時間
	const float INTRO_END_TIME = INTRO_FADE_OUT_START + INTRO_FADE_OUT_TIME;                      // 演出が終わる時間

	const float CLEAR_WAIT = 2.0f;   // ボスを倒してから、面クリアの演出を始めるまでの時間(秒)
	const bool DEBUG_START_AT_BOSS = false;   // 確認用:true にすると、雑魚と中ボスを飛ばして、最初からボス戦にする(確認が終わったら false)

	// ---- 中ボスの前の出現予定(ステージ開始からの時間) ----
	// 書き方: { 時間, 敵の種類, X, Y }
	const SpawnData BEFORE_MIDBOSS[] =
	{
		{ 3.0f, enType_Orbspike,   -450.0f,  240.0f },   // 左上 ダマトゲ
		{ 3.0f, enType_Orbspike,    450.0f,  240.0f },   // 右上 ダマトゲ

		{ 6.0f, enType_Grainspike,   -450.0f,   60.0f },   // 左中 コメトゲ
		{ 6.0f, enType_Grainspike,    450.0f,   60.0f },   // 右中 コメトゲ

		{ 9.0f, enType_Orbspike,      0.0f,  240.0f },   // 中央上 ダマトゲ
		{ 9.0f, enType_Orbspike,   -450.0f,  240.0f },   // 左上 ダマトゲ

		{ 12.0f, enType_Grainspike,   -450.0f,  240.0f },   // 左上 コメトゲ
		{ 12.0f, enType_Grainspike,    450.0f,  240.0f },   // 右上 コメトゲ

		{ 15.0f, enType_Orbspike,   -450.0f,   60.0f },   // 左中 ダマトゲ
		{ 15.0f, enType_Orbspike,    450.0f,   60.0f },   // 右中 ダマトゲ
		{ 15.0f, enType_Grainspike,      0.0f,  240.0f },   // 中央上 コメトゲ
		{ 15.0f, enType_Grainspike,    450.0f,  240.0f },   // 右上 コメトゲ

		{ 18.0f, enType_Pelletspike,   -450.0f,  240.0f },   // 左上 ツブトゲ
		{ 18.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ

		{ 21.0f, enType_Orbspike,   -450.0f,   60.0f },   // 左中 ダマトゲ
		{ 21.0f, enType_Orbspike,      0.0f,  240.0f },   // 中央上 ダマトゲ
		{ 21.0f, enType_Grainspike,    450.0f,   60.0f },   // 右中 コメトゲ

		{ 24.0f, enType_Pelletspike,   -450.0f,  240.0f },   // 左上 ツブトゲ
		{ 24.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ
	};

	// ---- 中ボス撃破後の出現予定(中ボスを倒してからの時間) ----
	const SpawnData AFTER_MIDBOSS[] =
	{
		{ 3.0f, enType_Orbspike,   -450.0f,  240.0f },   // 左上 ダマトゲ
		{ 3.0f, enType_Orbspike,      0.0f,  240.0f },   // 中央上 ダマトゲ
		{ 3.0f, enType_Orbspike,    450.0f,  240.0f },   // 右上 ダマトゲ

		{ 6.0f, enType_Grainspike,   -450.0f,   60.0f },   // 左中 コメトゲ
		{ 6.0f, enType_Grainspike,      0.0f,  240.0f },   // 中央上 コメトゲ
		{ 6.0f, enType_Grainspike,    450.0f,   60.0f },   // 右中 コメトゲ

		{ 9.0f, enType_Pelletspike,   -450.0f,  240.0f },   // 左上 ツブトゲ
		{ 9.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ

		{ 12.0f, enType_Orbspike,   -450.0f,   60.0f },   // 左中 ダマトゲ
		{ 12.0f, enType_Orbspike,    450.0f,   60.0f },   // 右中 ダマトゲ
		{ 12.0f, enType_Grainspike,   -450.0f,  240.0f },   // 左上 コメトゲ
		{ 12.0f, enType_Grainspike,    450.0f,  240.0f },   // 右上 コメトゲ

		{ 15.0f, enType_Orbspike,   -450.0f,  240.0f },   // 左上 ダマトゲ
		{ 15.0f, enType_Orbspike,      0.0f,  240.0f },   // 中央上 ダマトゲ
		{ 15.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ

		{ 18.0f, enType_Grainspike,   -450.0f,   60.0f },   // 左中 コメトゲ
		{ 18.0f, enType_Grainspike,    450.0f,   60.0f },   // 右中 コメトゲ
		{ 18.0f, enType_Pelletspike,   -450.0f,  240.0f },   // 左上 ツブトゲ
		{ 18.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ

		{ 21.0f, enType_Orbspike,   -450.0f,  240.0f },   // 左上 ダマトゲ
		{ 21.0f, enType_Orbspike,    450.0f,  240.0f },   // 右上 ダマトゲ
		{ 21.0f, enType_Grainspike,   -450.0f,   60.0f },   // 左中 コメトゲ
		{ 21.0f, enType_Grainspike,    450.0f,   60.0f },   // 右中 コメトゲ
		{ 21.0f, enType_Pelletspike,      0.0f,  240.0f },   // 中央上 ツブトゲ
		{ 21.0f, enType_Pelletspike,      0.0f,   60.0f },   // 中央 ツブトゲ

		{ 24.0f, enType_Pelletspike,   -450.0f,  240.0f },   // 左上 ツブトゲ
		{ 24.0f, enType_Pelletspike,      0.0f,  240.0f },   // 中央上 ツブトゲ
		{ 24.0f, enType_Pelletspike,    450.0f,  240.0f },   // 右上 ツブトゲ

		{ 27.0f, enType_Orbspike,   -450.0f,   60.0f },   // 左中 ダマトゲ
		{ 27.0f, enType_Orbspike,      0.0f,  240.0f },   // 中央上 ダマトゲ
		{ 27.0f, enType_Orbspike,    450.0f,   60.0f },   // 右中 ダマトゲ
		{ 27.0f, enType_Grainspike,   -450.0f,  240.0f },   // 左上 コメトゲ
		{ 27.0f, enType_Grainspike,    450.0f,  240.0f },   // 右上 コメトゲ
	};

	// 最初は速く、終わりに向かってゆっくりになる動き(0〜1 → 0〜1)
	float EaseOutCubic(float rate)
	{
		float rest = 1.0f - rate;
		return 1.0f - rest * rest * rest;
	}

	// 値を 0〜1 の範囲に収める
	float Clamp01(float value)
	{
		return max(0.0f, min(1.0f, value));
	}

	// 表の数(配列全体の大きさ ÷ 1件の大きさ)
	const int BEFORE_MIDBOSS_COUNT = sizeof(BEFORE_MIDBOSS) / sizeof(BEFORE_MIDBOSS[0]);
	const int AFTER_MIDBOSS_COUNT = sizeof(AFTER_MIDBOSS) / sizeof(AFTER_MIDBOSS[0]);

	// 画面に残っている敵の弾を、全部使い終わりにする(弾は使い回すので、消さずに取っておく)
	void DeleteAllEnemyBullets()
	{
		EnemyBullet::DeactivateAll();
	}

	// 雑魚(や中ボス・ボス)が、まだ生きているか
	bool IsAnyEnemyAlive()
	{
		for (Enemy* enemy : FindGOs<Enemy>("enemy"))
		{
			if (enemy->IsAlive())
			{
				return true;
			}
		}
		return false;
	}
}

bool Seaofclouds::Start()
{
	if (DEBUG_START_AT_BOSS)
	{
		isIntroFinished = true;   // 確認用:演出は出さない
		SpawnBoss();   // ボスの曲も、ここで流れる
		return true;
	}

	InitIntro();
	PlayBgm(enBgm_Stage);
	return true;
}

// 流していた曲を止めて、指定の曲をループで流す(面が終わるときは Game::ClearStage が止める)
void Seaofclouds::PlayBgm(EnBgm bgmType)
{
	StopBgm();

	const BgmInfo& info = BGM_INFO[bgmType];
	g_soundEngine->ResistWaveFileBank(info.number, info.path);   // 同じ番号は2回目から何もしないので、やり直しても大丈夫

	SoundSource* bgm = NewGO<SoundSource>(0, BGM_NAME);
	bgm->Init(info.number);
	bgm->SetVolume(BGM_VOLUME);
	bgm->Play(true);
}

// 流している曲を止める(流していなければ、何もしない)
void Seaofclouds::StopBgm()
{
	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		DeleteGO(bgm);
	}
}

void Seaofclouds::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	// 始まりの暗転が残っているあいだは、時間を進めない(面の始まりの演出と、時間をそろえるため)
	Game* game = FindGO<Game>("game");
	if (game != nullptr && game->IsFadingIn())
	{
		return;
	}

	UpdateIntro();

	// 雑魚が残っているあいだ、または、画面に弾が残っているあいだは、出現の時間を止める(次の波へ進まない)
	bool isWaitingDefeat = (phase == enPhase_BeforeMidBoss || phase == enPhase_AfterMidBoss) && (IsAnyEnemyAlive() || EnemyBullet::IsAnyActive());
	if (!isWaitingDefeat)
	{
		phaseTimer += g_gameTime->GetFrameDeltaTime();
	}

	switch (phase)
	{
	case enPhase_BeforeMidBoss:
		UpdateSpawn(BEFORE_MIDBOSS, BEFORE_MIDBOSS_COUNT);

		// 中ボスの時間になったら、中ボスを出す
		if (phaseTimer >= MIDBOSS_TIME)
		{
			SpawnMidBoss();
		}
		break;

	case enPhase_MidBoss:
		// 中ボスが倒されたら、撃破後の区間へ進む
		if (midBoss == nullptr || !midBoss->IsAlive())
		{
			midBoss = nullptr;
			StartAfterMidBoss();
		}
		break;

	case enPhase_AfterMidBoss:
		UpdateSpawn(AFTER_MIDBOSS, AFTER_MIDBOSS_COUNT);

		// ボスの時間になったら、ボスを出す
		if (phaseTimer >= BOSS_TIME)
		{
			SpawnBoss();
		}
		break;

	case enPhase_Boss:
		// ボスが倒されたら、ステージクリア
		if (boss == nullptr || !boss->IsAlive())
		{
			boss = nullptr;
			phase = enPhase_Clear;
			phaseTimer = 0.0f;         // クリア画面を出すまでの待ち時間を数え直す
			DeleteAllEnemyBullets();   // 残っている敵の弾を消す
			StopBgm();                 // ボスの曲を止める
		}
		break;

	case enPhase_Clear:
		UpdateClear();
		break;
	}
}

// 時間が来た予定を、順番に出していく
void Seaofclouds::UpdateSpawn(const SpawnData* table, int tableCount)
{
	while (nextIndex < tableCount && table[nextIndex].time <= phaseTimer)
	{
		Spawn(table[nextIndex]);
		nextIndex++;
	}
}

// 敵を1体、予定の座標に出す
void Seaofclouds::Spawn(const SpawnData& data)
{
	Enemy* enemy = nullptr;

	switch (data.type)
	{
	case enType_Orbspike:
		enemy = NewGO<Orbspike>(0, "enemy");
		break;
	case enType_Grainspike:
		enemy = NewGO<Grainspike>(0, "enemy");
		break;
	case enType_Pelletspike:
		enemy = NewGO<Pelletspike>(0, "enemy");
		break;
	}

	if (enemy == nullptr)
	{
		return;
	}

	enemy->SetPosition(Vector3(data.x, data.y, ENEMY_Z));
}

// 中ボス「ムラサキング」を出す
void Seaofclouds::SpawnMidBoss()
{
	midBoss = NewGO<PurpleBaron>(0, "enemy");   // 名前を "enemy" にすると、プレイヤーの弾が当たる
	midBoss->SetPosition(Vector3(MIDBOSS_X, MIDBOSS_Y, ENEMY_Z));
	CreateHpBar(midBoss);
	phase = enPhase_MidBoss;
	PlayBgm(enBgm_MidBoss);   // 中ボスの曲に切りかえる
	Game::PlaySe(enSe_BossAppear);
}

// ボス「ニセオニ」を出す
void Seaofclouds::SpawnBoss()
{
	boss = NewGO<FauxOni>(0, "enemy");   // 名前を "enemy" にすると、プレイヤーの弾が当たる
	boss->SetPosition(Vector3(BOSS_X, BOSS_Y, ENEMY_Z));
	CreateHpBar(boss);
	phase = enPhase_Boss;
	PlayBgm(enBgm_Boss);   // ボスの曲に切りかえる
	Game::PlaySe(enSe_BossAppear);
	FindGO<BossHpBar>("bosshpbar")->SetShowLabel(true);   // ボスのときだけ「BOSS」の文字を出す
}

// 敵の体力バーを出す(敵が倒されると、バーも消える)
void Seaofclouds::CreateHpBar(Enemy* target)
{
	BossHpBar* hpBar = NewGO<BossHpBar>(1, "bosshpbar");
	hpBar->SetTarget(target);
}

// 中ボス撃破後の区間へ進む(時間と予定の番号を最初に戻す)
void Seaofclouds::StartAfterMidBoss()
{
	phase = enPhase_AfterMidBoss;
	phaseTimer = 0.0f;
	nextIndex = 0;
	PlayBgm(enBgm_Stage);   // 道中の曲に戻す
}

// ボス撃破から少し待って、面クリアの演出を始める
void Seaofclouds::UpdateClear()
{
	if (isStageFinished)
	{
		return;
	}

	if (phaseTimer < CLEAR_WAIT)
	{
		return;
	}

	isStageFinished = true;

	// 「STAGE CLEAR」の演出を始める(暗転したところで、演出が次の面へ切りかえる)
	NewGO<StageClear>(5, "stageclear");
}

// ---------- 面の始まりの演出 ----------

// 絵を読み込んで、位置を決める(はじめは、透明)
void Seaofclouds::InitIntro()
{
	introLabelRender.Init(INTRO_LABEL_PATH, INTRO_WIDTH, INTRO_HEIGHT);
	introLabelRender.SetPosition(Vector3(0.0f, INTRO_Y, 0.0f));

	introNameRender.Init(INTRO_NAME_PATH, INTRO_WIDTH, INTRO_HEIGHT);
	introNameRender.SetPosition(Vector3(INTRO_SLIDE_DISTANCE, INTRO_Y, 0.0f));

	SetIntroAlpha(introLabelRender, 0.0f);
	SetIntroAlpha(introNameRender, 0.0f);
}

// 「STAGE 1」とラインがふわっと出る → 面の名前が右から滑り込む → 見せて、消える
void Seaofclouds::UpdateIntro()
{
	if (isIntroFinished)
	{
		return;
	}

	introTimer += g_gameTime->GetFrameDeltaTime();
	if (introTimer >= INTRO_END_TIME)
	{
		isIntroFinished = true;
		return;
	}

	// 消えるときの濃さ(消え始めるまでは 1)
	float exitAlpha = 1.0f - Clamp01((introTimer - INTRO_FADE_OUT_START) / INTRO_FADE_OUT_TIME);

	// 「STAGE 1」とライン:ふわっと濃くなる
	SetIntroAlpha(introLabelRender, Clamp01(introTimer / INTRO_LABEL_IN_TIME) * exitAlpha);

	// 面の名前:右から滑り込みながら、濃くなる
	float nameRate = Clamp01((introTimer - INTRO_NAME_START) / INTRO_NAME_IN_TIME);
	float slideX = INTRO_SLIDE_DISTANCE * (1.0f - EaseOutCubic(nameRate));
	introNameRender.SetPosition(Vector3(slideX, INTRO_Y, 0.0f));
	SetIntroAlpha(introNameRender, nameRate * exitAlpha);
}

void Seaofclouds::SetIntroAlpha(SpriteRender& render, float alpha)
{
	render.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	render.Update();
}

void Seaofclouds::Render(RenderContext& rc)
{
	// 演出が終わったら、描かない
	if (isIntroFinished)
	{
		return;
	}

	introLabelRender.Draw(rc);
	introNameRender.Draw(rc);
}