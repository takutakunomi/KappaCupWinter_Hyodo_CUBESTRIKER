#pragma once
// 【ファイルの役割】面の進行の共通部分(各面の進行役の親クラス)
//   できること:時間どおりの隊列の出現・中ボスとボスの登場・曲の切りかえ・体力バーの表示・面クリアへの進行
//   つながり:Formation で並べ方を決める。StageStart・BgmPlayer・BossHpBar・StageClear と連携する。各面の進行役(Seaofclouds〜Crimsonsky)が継承する
#include "StageStart.h"
#include "BgmPlayer.h"
#include "Formation.h"

class Enemy;

// 雑魚の種類(A・B・C がどの敵かは、面ごとの子クラスが決める)
enum EnZako
{
	enZako_A,
	enZako_B,
	enZako_C,
};

// 出現の予定1件ぶん
struct SpawnData
{
	float time;                // 出現する時間(ステージ開始から・秒)
	EnZako type;               // 雑魚の種類
	EnFormation formation;     // 隊列(横一列・V字・ランダム・挟み撃ち)
	int count;                 // 出す数
};

// 面で流す曲(順番は、StageInfo の bgmPaths と同じにする)
enum EnBgm
{
	enBgm_Stage,     // 道中
	enBgm_MidBoss,   // 中ボス戦
	enBgm_Boss,      // ボス戦
	enBgm_Count,     // 曲の数(表の大きさ)
};

// 面ごとに違うもの(子クラスが、この表を作って渡す)
struct StageInfo
{
	const char* introLabelPath;    // 面の始まりの演出の絵(「STAGE 1」など)。nullptr なら、演出を出さない
	const char* introNamePath;     // 面の名前の絵
	const char* bgmPaths[enBgm_Count];   // 曲のファイル(道中・中ボス・ボス)
	float midBossTime;             // 中ボスが出る時間(ステージ開始から)
	float bossTime;                // ボスが出る時間(ステージ開始から。中ボス戦のあいだは時間を止める)
	const SpawnData* beforeMidBoss;    // 中ボスの前の出現予定
	int beforeMidBossCount;
	const SpawnData* afterMidBoss;     // 中ボスを倒したあとの出現予定(時間は、中ボスが出た時間からの続き)
	int afterMidBossCount;
};

// 面の進行役の親クラス(単体では作れない)
//   子クラスは、面の表(StageInfo)と、敵を作る3つの関数だけを書けばよい
class StageBase : public IGameObject
{
public:
	StageBase() {}
	virtual ~StageBase() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

protected:
	// ---- 子クラスが必ず書くもの ----
	virtual const StageInfo& GetInfo() const = 0;                        // 面の表
	virtual Enemy* CreateZako(EnZako kind, float x, float y) = 0;        // 雑魚を作って、位置を決めて返す(名前は "enemy")
	virtual Enemy* CreateMidBoss() = 0;                                  // 中ボスを作って、位置を決めて返す
	virtual Enemy* CreateBoss() = 0;                                     // ボスを作って、位置を決めて返す

	// ---- 子クラスが使える道具 ----
	static Vector3 CalcEnemyPosition(float x, float y);   // 画面の位置(X, Y)から、敵を置く3Dの位置を求める

private:
	// ステージの区間
	enum EnPhase
	{
		enPhase_BeforeMidBoss,   // 中ボスの前
		enPhase_MidBoss,         // 中ボス戦
		enPhase_AfterMidBoss,    // 中ボス撃破後
		enPhase_Warning,         // ボスが出る前の「WARNING」の演出
		enPhase_Boss,            // ボス戦
		enPhase_Clear,           // ステージクリア
	};

	void UpdateSpawn(const SpawnData* table, int tableCount);   // 時間が来た予定の敵を出す
	void Spawn(const SpawnData& data);                           // 予定1件ぶんの隊列を決めて、1体目を出す
	void UpdateGroup();                                          // 隊列の敵を、0.5秒おきに1体ずつ出していく
	void SpawnMidBoss();                                         // 中ボスを出す
	void StartWarning();                                         // 「WARNING」の演出を始める(終わったら、ボスを出す)
	void SpawnBoss();                                            // ボスを出す
	void CreateHpBar(Enemy* target);                             // 体力バーを出す
	void StartAfterMidBoss();                                    // 中ボス撃破後の区間へ進む
	void PlayBgm(EnBgm bgmType);                                 // 流していた曲を止めて、指定の曲を流す
	void StopBgm();                                              // 曲を止める
	void UpdateClear();                                          // 少し待って、次の面へ進む

private:
	EnPhase phase = enPhase_BeforeMidBoss;
	float phaseTimer = 0.0f;   // いまの区間が始まってからの経過時間(秒)
	int nextIndex = 0;         // 次に出す予定の番号
	Enemy* midBoss = nullptr;  // 出している中ボス
	Enemy* boss = nullptr;     // 出しているボス
	bool isStageFinished = false; // 次の面へ進む合図を出したか

	// 隊列の敵を、1体ずつ出していくための記録
	EnZako groupType = enZako_A;                               // いま出している隊列の敵の種類
	Formation::Position groupPositions[Formation::MAX_COUNT];  // 出す位置(出す順番に並んでいる)
	int groupCount = 0;       // 隊列の数
	int groupNext = 0;        // 次に出す番号(groupCount になったら、出し終わり)
	float groupTimer = 0.0f;  // 前の1体を出してからの時間(秒)

	StageStart stageStart;               // 面の始まりの演出
	BgmPlayer bgm;                       // 流している曲
};