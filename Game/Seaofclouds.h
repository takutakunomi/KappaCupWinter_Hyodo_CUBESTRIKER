#pragma once

class Enemy;

// 敵の種類
enum EnEnemyType
{
	enType_Orbspike,      // ダマトゲ
	enType_Grainspike,    // コメトゲ
	enType_Pelletspike,   // ツブトゲ
};

// 出現の予定1件ぶん
struct SpawnData
{
	float time;          // 出現する時間(秒)
	EnEnemyType type;    // 敵の種類
	float x;             // 出現する X
	float y;             // 出現する Y
};

// 1面で流す曲(順番は、Seaofclouds.cpp の表と同じにする)
enum EnBgm
{
	enBgm_Stage,     // 道中
	enBgm_MidBoss,   // 中ボス戦
	enBgm_Boss,      // ボス戦
	enBgm_Count,     // 曲の数(表の大きさ)
};

// 1面「昼の雲海」:時間になったら、予定どおりに敵を出す
class Seaofclouds : public IGameObject
{
public:
	Seaofclouds() {}
	~Seaofclouds() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	// ステージの区間
	enum EnPhase
	{
		enPhase_BeforeMidBoss,   // 中ボスの前
		enPhase_MidBoss,         // 中ボス戦
		enPhase_AfterMidBoss,    // 中ボス撃破後
		enPhase_Boss,            // ボス戦
		enPhase_Clear,           // ステージクリア
	};

	void UpdateSpawn(const SpawnData* table, int tableCount);   // 時間が来た予定の敵を出す
	void Spawn(const SpawnData& data);                           // 敵を1体出す
	void StartAfterMidBoss();                                    // 中ボス撃破後の区間へ進む
	void SpawnMidBoss();                                         // 中ボスを出す
	void SpawnBoss();                                            // ボスを出す
	void CreateHpBar(Enemy* target);                             // 体力バーを出す
	void PlayBgm(EnBgm bgmType);                                 // 流していた曲を止めて、指定の曲を流す
	void StopBgm();                                              // 曲を止める
	void UpdateClear();                                          // 少し待って、次の面へ進む

	// ---- 面の始まりの演出(「STAGE 1」と面の名前) ----
	void InitIntro();                                            // 演出の絵を読み込んで、位置を決める
	void UpdateIntro();                                          // 演出を進める(終わったら、何もしない)
	void SetIntroAlpha(SpriteRender& render, float alpha);       // 絵の濃さを変える(0 で透明、1 で不透明)

private:
	EnPhase phase = enPhase_BeforeMidBoss;
	float phaseTimer = 0.0f;   // いまの区間が始まってからの経過時間(秒)
	int nextIndex = 0;         // 次に出す予定の番号
	Enemy* midBoss = nullptr;  // 出している中ボス
	Enemy* boss = nullptr;     // 出しているボス
	bool isStageFinished = false; // 次の面へ進む合図を出したか

	SpriteRender introLabelRender;       // 「STAGE 1」の文字と、左右のライン
	SpriteRender introNameRender;        // 面の名前(昼の雲海)
	float introTimer = 0.0f;             // 演出が始まってからの時間(秒)
	bool isIntroFinished = false;        // 演出が終わったか
};