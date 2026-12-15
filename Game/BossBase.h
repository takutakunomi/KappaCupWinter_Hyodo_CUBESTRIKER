#pragma once
// 【ファイルの役割】中ボス・ボスの親クラス
//   できること:HPに合わせた弾の切りかえ・撃つ弾の設定の表の読み取り・撃ってよい時間の切りかえ(止まっている間だけ撃つ敵用)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ。WindBird・Cumulus・DuskWhale・SunsetSol が継承する
#include "Enemy.h"
#include "Bulletpattern.h"

// 弾の撃ち方の種類
enum ShotPattern
{
	enPattern_Aimed,    // 自機狙い
	enPattern_Fan,      // 扇状
	enPattern_Spread,   // ばらまき
	enPattern_Ring,     // 全方位(輪になって広がる)
};

// 弾1種類ぶんの設定(1行が1種類。HPが減るごとに、上から順に撃ち始める)
struct ShotSetting
{
	EnBulletType type;   // 弾の種類(見た目)
	ShotPattern pattern; // 撃ち方
	float interval;      // 撃つ間隔(秒)
	float speed;         // 弾の速さ
	int count;           // 1回に撃つ数
	float angle;         // 扇状: 弾と弾の間の角度 / ばらまき: ばらける範囲(度) / 全方位: 輪の広がり(度)
};

// 中ボス・ボスの親クラス(単体では作れない)
//   できること:HPが減るごとに、撃つ弾の種類を1つずつ増やす(HPが決めた数だけ減るごとに、次の段階へ進む)
//   子クラスは、モデル・大きさ・HP・得点と、弾の設定の表を決めるだけでよい
class BossBase : public Enemy
{
public:
	static const int MAX_STEP_COUNT = 5;   // 段階の数の、最大

protected:
	// ---- 子クラスが必ず書くもの ----
	virtual const ShotSetting* GetShotSettings() = 0;   // 弾の設定の表(段階ごとに1行)
	virtual int GetStepCount() const = 0;                      // 段階の数(表の行数。MAX_STEP_COUNT 以下)
	virtual int GetHpPerStep() const;                          // HPがいくつ減るごとに、次の段階へ進むか(書かなければ、最大HPを段階の数で等分する)

	// ---- 子クラスが書いてもよいもの ----
	virtual bool CanShoot() const { return true; }   // 撃ってよい状態か(止まっている間だけ撃つ敵は、false を返す時間を作る)

	void OnUpdate() override;   // HPに合わせて、いまの段階の弾を撃つ

private:
	int CalcStepIndex() const;                                   // 減ったHPから、いまが何段階目かを求める(0 〜 段階の数-1)
	void Shoot(const ShotSetting& setting);                      // 設定の撃ち方で、1回撃つ

private:
	float shotTimers[MAX_STEP_COUNT] = {};   // 段階ごとの、前に撃ってからの時間(秒)
};