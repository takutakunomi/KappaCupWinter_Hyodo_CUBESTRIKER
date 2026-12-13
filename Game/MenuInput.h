#pragma once

// メニューの選びかたを読む(十字キーと、左スティック)
//   スティックは、倒した瞬間だけ「動かした」とする(倒しっぱなしで、走り続けないように)
//   メニューごとに1つ持って使う(前のフレームの状態を覚えているため)
class MenuInput
{
public:
	// 選ぶものを動かす向きを読む。前へ:-1  次へ:+1  動かない:0
	//   isSideBySide が false:縦に並ぶ(上が前、下が次)  true:横に並ぶ(左が前、右が次)
	int ReadMove(bool isSideBySide);

	void Reset() { wasStickTilted = false; }   // メニューを開き直すときに呼ぶ

private:
	bool wasStickTilted = false;   // 前のフレームで、スティックを倒していたか
};