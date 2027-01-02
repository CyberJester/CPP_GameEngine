#pragma once

#include <cstdint>

class GameTimer
{
public:
	int Initialize();
	bool Reset();
	bool Start();
	bool Stop();
	void Tick();
	double GetDeltaTime();
	double GetTotalTime();
	int GetMeasuredRate();

private:
	int64_t m_frequency = 0;
	int64_t m_baseTime = 0;
	int64_t m_previousTime = 0;
	int64_t m_currentTime = 0;
	int64_t m_pausedTime = 0;
	int64_t m_stopTime = 0;

	double m_deltaTime = 0.0;
	double m_fpsElapsed = 0.0;

	int m_measuredrate = 0;
	int m_frameCount = 0;

	bool m_isStopped = false;
};