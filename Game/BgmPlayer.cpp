#include "stdafx.h"
#include "BgmPlayer.h"

void BgmPlayer::Init(int bgmNumber, const char* bgmPath, const char* bgmName, float bgmVolume)
{
	number = bgmNumber;
	path = bgmPath;
	name = bgmName;
	volume = bgmVolume;
}

void BgmPlayer::Start()
{
	g_soundEngine->ResistWaveFileBank(number, path);   // 同じ番号は2回目から何もしないので、やり直しても大丈夫

	SoundSource* bgm = NewGO<SoundSource>(0, name);
	bgm->Init(number);
	bgm->SetVolume(volume);
	bgm->Play(true);
}

void BgmPlayer::Stop()
{
	if (name == nullptr)
	{
		return;   // まだ Init していない
	}

	SoundSource* bgm = FindGO<SoundSource>(name);
	if (bgm != nullptr)
	{
		DeleteGO(bgm);
	}
}