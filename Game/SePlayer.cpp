#include "stdafx.h"
#include "SePlayer.h"

namespace
{
	// 音の登録番号。0〜7 は、BGM(0:道中 3:ゲームオーバー 4:ゲームクリア 5:タイトル 6:中ボス 7:ボス)と、
	// 自機のショット(1)・被弾(2)で使っているので、効果音は 8 から順に使う
	const int SE_NUMBER_START = 8;

	struct SeInfo
	{
		const char* path;     // 音のファイル
		float volume;         // 音量(0.0〜1.0)
		float minInterval;    // 同じ音を、続けて鳴らさない時間(秒)。連続で鳴ると、うるさくなる音に使う
	};

	// EnSe と同じ順番で書く
	const SeInfo SE_INFO[enSe_Count] =
	{
		{ "Assets/music/se/ingame/enemydefeat.wav",    0.7f, 0.03f },   // 雑魚を倒した
		{ "Assets/music/se/ingame/enemyhit.wav",       0.35f, 0.06f },  // 敵に弾が当たった(連射で鳴るので、間をあける)
		{ "Assets/music/se/outgame/menumove.wav",      0.5f, 0.0f },    // メニューの選択を動かした
		{ "Assets/music/se/outgame/menudecide.wav",    0.6f, 0.0f },    // メニューで決めた
		{ "Assets/music/se/ingame/bossdefeat.wav",     0.8f, 0.0f },    // 中ボス・ボスを倒した
		{ "Assets/music/se/outgame/resultcount.wav",   0.4f, 0.05f },   // リザルトの数字が回る(短い音を、続けて鳴らす)
		{ "Assets/music/se/outgame/resultrank.wav",    0.8f, 0.0f },    // リザルトのメダルを置いた
		{ "Assets/music/se/outgame/gameclearlogo.wav", 0.7f, 0.0f },    // ゲームクリアのロゴが出た
		{ "Assets/music/se/outgame/gameoverdrop.wav",  0.7f, 0.0f },    // ゲームオーバーの文字が落ちる
		{ "Assets/music/se/ingame/stageclear.wav",     0.7f, 0.0f },    // 面クリアの演出
		{ "Assets/music/se/ingame/bossappear.wav",     0.7f, 0.0f },    // 中ボス・ボスが出た
		{ "Assets/music/se/ingame/pause.wav",          0.5f, 0.0f },    // 一時停止を開く・閉じる
	};

	ULONGLONG lastPlayTick[enSe_Count] = {};   // 前に鳴らした時刻(ミリ秒)

	// 音を登録する(同じ番号は2回目から何もしないので、何度呼んでも大丈夫)
	void RegisterSe(EnSe se)
	{
		g_soundEngine->ResistWaveFileBank(SE_NUMBER_START + se, SE_INFO[se].path);
	}
}

// すべての効果音を、先に読み込んでおく
void SePlayer::Preload()
{
	for (int i = 0; i < enSe_Count; i++)
	{
		RegisterSe(static_cast<EnSe>(i));
	}
}

// 効果音を1回鳴らす
void SePlayer::Play(EnSe se)
{
	// 前に鳴らしてから、まだ間をあける時間が過ぎていなければ、鳴らさない
	ULONGLONG now = GetTickCount64();
	if (now - lastPlayTick[se] < static_cast<ULONGLONG>(SE_INFO[se].minInterval * 1000.0f))
	{
		return;
	}
	lastPlayTick[se] = now;

	RegisterSe(se);   // 先に読み込んでいなくても、鳴らせるようにしておく

	SoundSource* sound = NewGO<SoundSource>(0);
	sound->Init(SE_NUMBER_START + se);
	sound->SetVolume(SE_INFO[se].volume);
	sound->Play(false);
}