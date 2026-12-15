#pragma once
// 【ファイルの役割】敵の隊列
//   できること:横一列・V字・ランダム・挟み撃ちの出現位置づくり
//   つながり:Seaofclouds だけが使う。敵の種類は知らず、位置だけを返す

// 敵の隊列(同じ時間に出る敵を、どう並べるか)
enum EnFormation
{
	enFormation_Line,     // 横一列
	enFormation_V,        // V字(まん中がいちばん下)
	enFormation_Random,   // ランダム
	enFormation_Pincer,   // 挟み撃ち(左右から)
};

// 隊列から、敵の出現位置を決める
//   使うところ:Seaofclouds が、出現の予定1件ぶんの敵を並べるときに使う
namespace Formation
{
	static const int MAX_COUNT = 6;   // 1つの隊列に出せる、敵の数の最大(かくつき対策で、設計書も最大6体)

	// 出現位置1つぶん(画面の中央が0、右と上がプラス)
	struct Position
	{
		float x = 0.0f;
		float y = 0.0f;
	};

	// 隊列の形に合わせて、count 体ぶんの位置を out に入れる(count は MAX_COUNT 以下)
	// 位置は、出す順番に並べてある(横一列・V字は左から、挟み撃ちは左右交互に上から)
	void MakePositions(EnFormation formation, int count, Position out[MAX_COUNT]);
}