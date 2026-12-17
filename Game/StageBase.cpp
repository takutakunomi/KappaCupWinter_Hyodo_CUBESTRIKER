// 【ファイルの役割】面の進行の共通部分(各面の進行役の親クラス)
//   できること:時間どおりの隊列の出現・中ボスとボスの登場・曲の切りかえ・体力バーの表示・面クリアへの進行
//   つながり:Formation で並べ方を決める。StageStart・BgmPlayer・BossHpBar・StageClear と連携する。各面の進行役(Seaofclouds〜Crimsonsky)が継承する
#include "stdafx.h"
#include "StageBase.h"
#include "Game.h"
#include "Enemy.h"
#include "BossHpBar.h"
#include "StageClear.h"
#include "BossWarning.h"
#include "EnemyBullet.h"

namespace
{
	const float ENEMY_Z = 1500.0f;      // 敵がいる奥行き(固定)

	// ---- BGM ----
	// 音の登録番号(ほかの音と重ならない番号にする)。EnBgm と同じ順番で書く
	// (0:道中 1:ショット 2:被弾 3:ゲームオーバー 4:ゲームクリア 5:タイトル は、ほかで使用中)
	const int BGM_NUMBERS[enBgm_Count] = { 0, 6, 7 };
	const char* BGM_NAME = "bgm";                                 // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)

	const float CLEAR_WAIT = 2.0f;        // ボスを倒してから、面クリアの演出を始めるまでの時間(秒)
	const float GROUP_INTERVAL = 0.5f;    // 隊列の敵を、1体ずつ出す間隔(秒)
	const bool DEBUG_START_AT_BOSS = false;   // 確認用:true にすると、雑魚と中ボスを飛ばして、最初からボス戦にする(確認が終わったら false)

	// 画面に残っている敵の弾を、全部使い終わりにする(弾は使い回すので、消さずに取っておく)
	void DeleteAllEnemyBullets()
	{
		BulletPool::DeactivateAll();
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

// 画面の位置(X, Y)から、敵を置く3Dの位置を求める
Vector3 StageBase::CalcEnemyPosition(float x, float y)
{
	return Vector3(x, y, ENEMY_Z);
}

bool StageBase::Start()
{
	if (DEBUG_START_AT_BOSS)
	{
		stageStart.Skip();   // 確認用:演出は出さない
		SpawnBoss();   // ボスの曲も、ここで流れる
		return true;
	}

	const StageInfo& info = GetInfo();
	if (info.introLabelPath != nullptr)
	{
		stageStart.Init(info.introLabelPath, info.introNamePath);
	}
	else
	{
		stageStart.Skip();   // 演出の絵がない面は、演出を出さない
	}

	PlayBgm(enBgm_Stage);
	return true;
}

// 流していた曲を止めて、指定の曲をループで流す(面が終わるときは Game::ClearStage が止める)
void StageBase::PlayBgm(EnBgm bgmType)
{
	bgm.Init(BGM_NUMBERS[bgmType], GetInfo().bgmPaths[bgmType], BGM_NAME, BGM_VOLUME);
	bgm.Stop();    // 流していた曲を止める
	bgm.Start();
}

// 流している曲を止める(流していなければ、何もしない)
void StageBase::StopBgm()
{
	bgm.Stop();
}

void StageBase::Update()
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

	const StageInfo& info = GetInfo();

	stageStart.Update();
	UpdateGroup();   // 隊列の敵を出していく(出現の時間が止まっていても、出しかけの隊列は出し切る)

	// 雑魚が残っているあいだ、または、画面に弾が残っているあいだは、出現の時間を止める(次の波へ進まない)
	bool isWaitingDefeat = (phase == enPhase_BeforeMidBoss || phase == enPhase_AfterMidBoss) && (IsAnyEnemyAlive() || BulletPool::IsAnyActive());
	if (!isWaitingDefeat)
	{
		phaseTimer += g_gameTime->GetFrameDeltaTime();
	}

	switch (phase)
	{
	case enPhase_BeforeMidBoss:
		UpdateSpawn(info.beforeMidBoss, info.beforeMidBossCount);

		// 中ボスの時間になったら、中ボスを出す
		if (phaseTimer >= info.midBossTime)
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
		UpdateSpawn(info.afterMidBoss, info.afterMidBossCount);

		// ボスの時間になったら、「WARNING」の演出を始める
		if (phaseTimer >= info.bossTime)
		{
			StartWarning();
		}
		break;

	case enPhase_Warning:
		// 演出が終わって消えたら、ボスを出す
		if (FindGO<BossWarning>("bosswarning") == nullptr)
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
void StageBase::UpdateSpawn(const SpawnData* table, int tableCount)
{
	while (nextIndex < tableCount && table[nextIndex].time <= phaseTimer)
	{
		Spawn(table[nextIndex]);
		nextIndex++;
	}
}

// 予定1件ぶんの隊列を決めて、1体目を出す(2体目からは、UpdateGroup が0.5秒おきに出す)
void StageBase::Spawn(const SpawnData& data)
{
	// 前の隊列が出しかけなら、先に全部出す
	while (groupNext < groupCount)
	{
		CreateZako(groupType, groupPositions[groupNext].x, groupPositions[groupNext].y);
		groupNext++;
	}

	groupType = data.type;
	groupCount = (data.count < Formation::MAX_COUNT) ? data.count : Formation::MAX_COUNT;
	Formation::MakePositions(data.formation, groupCount, groupPositions);

	groupNext = 0;
	groupTimer = 0.0f;
	if (groupCount > 0)
	{
		CreateZako(groupType, groupPositions[0].x, groupPositions[0].y);
		groupNext = 1;
	}
}

// 隊列の続きの敵を、0.5秒おきに1体ずつ出す
void StageBase::UpdateGroup()
{
	if (groupNext >= groupCount)
	{
		return;   // 出し終わっている
	}

	groupTimer += g_gameTime->GetFrameDeltaTime();
	if (groupTimer >= GROUP_INTERVAL)
	{
		groupTimer -= GROUP_INTERVAL;
		CreateZako(groupType, groupPositions[groupNext].x, groupPositions[groupNext].y);
		groupNext++;
	}
}

// 中ボスを出す
void StageBase::SpawnMidBoss()
{
	midBoss = CreateMidBoss();
	CreateHpBar(midBoss);
	phase = enPhase_MidBoss;
	PlayBgm(enBgm_MidBoss);   // 中ボスの曲に切りかえる
	SePlayer::Play(enSe_BossAppear);
}

// 「WARNING ボス接近!」の演出を始める(道中の曲は止める。ボスの曲は、ボスが出るときに流れる)
void StageBase::StartWarning()
{
	phase = enPhase_Warning;
	StopBgm();
	SePlayer::Play(enSe_BossAppear);   // 警告の音(ボスが出るときの音を、ここで鳴らす)
	NewGO<BossWarning>(5, "bosswarning");
}

// ボスを出す
void StageBase::SpawnBoss()
{
	boss = CreateBoss();
	CreateHpBar(boss);
	phase = enPhase_Boss;
	PlayBgm(enBgm_Boss);   // ボスの曲に切りかえる(登場の音は、WARNING の始まりに鳴らしてある)
	FindGO<BossHpBar>("bosshpbar")->SetShowLabel(true);   // ボスのときだけ「BOSS」の文字を出す
}

// 敵の体力バーを出す(敵が倒されると、バーも消える)
void StageBase::CreateHpBar(Enemy* target)
{
	BossHpBar* hpBar = NewGO<BossHpBar>(1, "bosshpbar");
	hpBar->SetTarget(target);
}

// 中ボス撃破後の区間へ進む(予定の番号を最初に戻す)
void StageBase::StartAfterMidBoss()
{
	phase = enPhase_AfterMidBoss;
	phaseTimer = GetInfo().midBossTime;   // 設計書の時間は、ステージ開始からの時間。中ボスが出た時間から続ける
	nextIndex = 0;
	PlayBgm(enBgm_Stage);   // 道中の曲に戻す
}

// ボス撃破から少し待って、面クリアの演出を始める
void StageBase::UpdateClear()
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

void StageBase::Render(RenderContext& rc)
{
	stageStart.Draw(rc);
}