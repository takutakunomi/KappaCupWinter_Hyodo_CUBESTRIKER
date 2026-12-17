// 【ファイルの役割】中ボス・ボスの親クラス
//   できること:HPに合わせた弾の切りかえ・撃つ弾の設定の表の読み取り・撃ってよい時間の切りかえ(止まっている間だけ撃つ敵用)・2連続の自機狙い・レーザー
//   つながり:Enemy を継承。弾は BulletPattern で撃つ。各面の中ボス・ボスが継承する
#include "stdafx.h"
#include "BossBase.h"

namespace
{
	const float SECOND_SHOT_DELAY = 0.25f;   // 2連続の、1発目と2発目の間(秒)
}

// いまの段階の弾だけを撃つ(段階が進むと、撃つ弾が切りかわる)
void BossBase::OnUpdate()
{
	UpdateSecondShot();

	const ShotSetting* settings = GetShotSettings();
	int step = CalcStepIndex();

	if (CanShoot() && CountUpTimer(shotTimers[step], settings[step].interval))
	{
		Shoot(settings[step]);
	}
}

// 段階が進むHPの量(子クラスが決めなければ、最大HPを段階の数で等分した量)
int BossBase::GetHpPerStep() const
{
	return GetMaxHp() / GetStepCount();
}

// 減ったHPから、いまが何段階目かを求める(0 〜 段階の数-1)
int BossBase::CalcStepIndex() const
{
	int lostHp = GetMaxHp() - GetHp();
	int index = lostHp / GetHpPerStep();
	return min(index, GetStepCount() - 1);
}

// 設定の撃ち方で、1回撃つ
void BossBase::Shoot(const ShotSetting& setting)
{
	switch (setting.pattern)
	{
	case enPattern_Aimed:
		BulletPattern::ShootAimed(position, setting.type, setting.speed, GetId());
		break;
	case enPattern_Fan:
		BulletPattern::ShootFan(position, setting.type, setting.speed, setting.count, setting.angle, GetId());
		break;
	case enPattern_Spread:
		BulletPattern::ShootSpread(position, setting.type, setting.speed, setting.count, setting.angle, GetId());
		break;
	case enPattern_Ring:
		BulletPattern::ShootRing(position, setting.type, setting.speed, setting.count, setting.angle, GetId());
		break;
	case enPattern_Double:
		BulletPattern::ShootAimed(position, setting.type, setting.speed, GetId());
		isSecondShotWaiting = true;   // 2発目は、少したってから撃つ
		secondShotTimer = SECOND_SHOT_DELAY;
		secondShotType = setting.type;
		secondShotSpeed = setting.speed;
		break;
	case enPattern_Laser:
		BulletPattern::ShootLaser(position, setting.type, setting.speed, GetId());
		break;
	}
}

// 2連続の2発目を、時間が来たら、そのときの自機の方向へ撃つ
void BossBase::UpdateSecondShot()
{
	if (!isSecondShotWaiting)
	{
		return;
	}

	secondShotTimer -= g_gameTime->GetFrameDeltaTime();
	if (secondShotTimer <= 0.0f)
	{
		isSecondShotWaiting = false;
		BulletPattern::ShootAimed(position, secondShotType, secondShotSpeed, GetId());
	}
}
