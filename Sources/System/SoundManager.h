#pragma once

#include <memory>

namespace Resource
{
	class ResourceBase;
}

/// <summary>
/// 効果音、BGMの再生を行う
/// </summary>
class SoundManager
{
private:

	SoundManager();
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator=(const SoundManager&) = delete;
	SoundManager(SoundManager&&) = delete;
	SoundManager& operator=(SoundManager&&) = delete;

public:

	~SoundManager() = default;

	/// <summary>
	/// クロスフェード処理を行う
	/// </summary>
	void Update();

	/// <summary>
	/// 効果音 (ループしない音) を再生する
	/// </summary>
	/// <param name="sound">音のリソース</param>
	void PlaySe(std::shared_ptr<Resource::ResourceBase> sound);
	
	/// <summary>
	/// BGM (ループする音) を再生する
	/// </summary>
	/// <param name="sound">音のリソース</param>
	void PlayBGM(std::shared_ptr<Resource::ResourceBase> bgm);

	/// <summary>
	/// 再生中のBGMを停止する
	/// </summary>
	void StopBGM();

	static SoundManager& GetInstance();

private:

	void CrossFading();

private:

	std::shared_ptr<Resource::ResourceBase> mCurrentBgmResource;

	std::shared_ptr<Resource::ResourceBase> mNextBgmResource;

	float mCurrentBgmVolume;

	float mNextBgmVolume;

	float mBgmFadeSpeed;

	bool mDoCrossFading;
};
