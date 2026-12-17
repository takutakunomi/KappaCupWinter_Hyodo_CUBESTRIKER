#pragma once
// 【ファイルの役割】面の種類
//   できること:面の順番の一覧(1面:昼の雲海・2面:夕焼けの空・3面:あらしの雲・4面:月夜の星空・5面:浮かぶ遺跡・6面:紅の空)
//   つながり:Game・BackGround が使う

// 面の種類(Game・BackGround など、面ごとに切りかえるものが共通で使う)
// 順番がそのまま面の順番。BackGround.cpp の表も、この順番で書く
enum EnStage
{
	enStage_Seaofclouds,   // 1面:昼の雲海
	enStage_Sunsetsky,     // 2面:夕焼けの空
	enStage_Stormclouds,   // 3面:あらしの雲
	enStage_Moonlitsky,    // 4面:月夜の星空
	enStage_Floatingruins, // 5面:浮かぶ遺跡
	enStage_Crimsonsky,    // 6面:紅の空
	enStage_Count,         // 面の数(いちばん最後に置く)
};