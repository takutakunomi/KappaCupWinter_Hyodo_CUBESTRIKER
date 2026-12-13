#pragma once

// BGMを流す・止める
//   画面ごとに、音の番号・ファイル・名前・音量を決めて使う
class BgmPlayer
{
public:
	// number:音の登録番号  path:音のファイル  name:止めるときに探す名前  volume:音量(0.0〜1.0)
	void Init(int number, const char* path, const char* name, float volume);

	void Start();   // 流し始める(くり返して流す)
	void Stop();    // 止める(もう止まっていれば、何もしない)

private:
	int number = 0;
	const char* path = nullptr;
	const char* name = nullptr;
	float volume = 0.0f;
};