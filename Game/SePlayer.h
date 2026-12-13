#pragma once

// 効果音の種類(SePlayer.cpp の SE_INFO と同じ順番にする)
enum EnSe
{
	enSe_EnemyDefeat,     // 雑魚を倒した
	enSe_EnemyHit,        // 敵に弾が当たった
	enSe_MenuMove,        // メニューの選択を動かした
	enSe_MenuDecide,      // メニューで決めた
	enSe_BossDefeat,      // 中ボス・ボスを倒した
	enSe_ResultCount,     // リザルトの数字が回る
	enSe_ResultRank,      // リザルトのメダルを置いた
	enSe_GameClearLogo,   // ゲームクリアのロゴが出た
	enSe_GameOverDrop,    // ゲームオーバーの文字が落ちる
	enSe_StageClear,      // 面クリアの演出
	enSe_BossAppear,      // 中ボス・ボスが出た
	enSe_Pause,           // 一時停止を開く・閉じる
	enSe_Count,           // 音の数(表の大きさ)
};

// 効果音を鳴らす(どの画面からでも、SePlayer::Play(enSe_MenuDecide); のように鳴らせる)
namespace SePlayer
{
	void Preload();         // すべての効果音を、先に読み込んでおく(鳴らす瞬間に、画面が止まらないように)
	void Play(EnSe se);     // 効果音を1回鳴らす(鳴り終わると、自動で消える)
}