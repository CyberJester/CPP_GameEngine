#include "GameTimer.h"
#include <Windows.h>

int GameTimer::Initialize()
{
    LARGE_INTEGER frequency;

    if (!QueryPerformanceFrequency(&frequency))
        return GetLastError();

    m_frequency = frequency.QuadPart;

    return 0;
}

bool GameTimer::Reset() 
{
    LARGE_INTEGER currentTime;

    if (!QueryPerformanceCounter(&currentTime))
        return false;

    m_baseTime = currentTime.QuadPart;
    m_previousTime = currentTime.QuadPart;
    m_currentTime = currentTime.QuadPart;

    m_pausedTime = 0;
    m_stopTime = 0;

    m_deltaTime = 0.0;
    m_fpsElapsed = 0.0;

    m_measuredrate = 0;
    m_frameCount = 0;

    m_isStopped = false;

    return true;
}

bool GameTimer::Start() 
{
    if (!m_isStopped)
        return false;

    LARGE_INTEGER startTime;

    if (!QueryPerformanceCounter(&startTime))
        return false;

    m_pausedTime += startTime.QuadPart - m_stopTime;

    m_previousTime = startTime.QuadPart;
    m_currentTime = startTime.QuadPart;

    m_deltaTime = 0.0;

    m_isStopped = false;

    return true;
}

bool GameTimer::Stop() 
{
    if (m_isStopped)
        return false;

    LARGE_INTEGER currentTime;

    if (!QueryPerformanceCounter(&currentTime))
        return false;

    m_stopTime = currentTime.QuadPart;
    m_isStopped = true;

    return true;
}

void GameTimer::Tick() 
{
    // check if timer is running
    if (m_isStopped)
    {
        m_deltaTime = 0.0;
        return;
    }

    LARGE_INTEGER currentTime;

    if (!QueryPerformanceCounter(&currentTime))
    {
        m_deltaTime = 0.0;
        return;
    }

    m_currentTime = currentTime.QuadPart;

    m_deltaTime = static_cast<double>(
        m_currentTime - m_previousTime) / m_frequency;

    m_previousTime = m_currentTime;

    if (m_deltaTime < 0.0)
        m_deltaTime = 0.0;

    // fps measurement
    m_fpsElapsed += m_deltaTime;
    m_frameCount++;

    if (m_fpsElapsed >= 1.0)
    {
        m_measuredrate = m_frameCount;
        m_frameCount = 0;
        m_fpsElapsed -= 1.0;
    }
}

double GameTimer::GetDeltaTime() 
{
    return m_deltaTime;
}

double GameTimer::GetTotalTime() 
{
    if (m_isStopped)
    {
        return static_cast<double>(
            m_stopTime - m_baseTime - m_pausedTime
            ) / m_frequency;
    }

    LARGE_INTEGER currentTime;

    if (!QueryPerformanceCounter(&currentTime))
        return 0.0;

    return static_cast<double>(
        currentTime.QuadPart - m_baseTime - m_pausedTime
        ) / m_frequency;
}

int GameTimer::GetMeasuredRate() 
{
    return m_measuredrate;
}