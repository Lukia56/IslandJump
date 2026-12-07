#pragma once

#include <chrono>

/// <summary>
/// 時間計算を行う
/// </summary>
class TimeManager
{
public:

	using clock = std::chrono::steady_clock;

	TimeManager() = delete;

	constexpr static float kFPS = 60.0f;

	static void Initialize();
	static void Update();

public:

	/// <summary>
	/// 前回のフレームから経過した時間を、タイムスケールを適用して取得する
	/// </summary>
	static float GetDeltaTime() { return mDeltaTime; }

	/// <summary>
	/// 現在の設定されているFPSの固定の1フレームの時間
	/// </summary>
	static long GetFixedDeltaTimeMs() { return mFixedDeltaTimeMs; }

	/// <summary>
	/// 前回のフレームから経過した時間を、タイムスケールを適用せずに取得する
	/// </summary>
	static float GetRawDeltaTime() { return mRawDeltaTime; }

	static float GetTimeScale() { return mTimeScale; }
	static float SetTimeScale(float timeScale) { mTimeScale = timeScale; }

	static clock::time_point GetPrevTime() { return mPrevTime; }

private:

	static float mDeltaTime;

	static long mFixedDeltaTimeMs;

	static float mRawDeltaTime;

	static float mTimeScale;

	static clock::time_point mPrevTime;
};
