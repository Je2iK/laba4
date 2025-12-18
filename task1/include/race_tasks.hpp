#pragma once
#include <string>
#include <mutex>
#include "sync_primitives.hpp"

extern const int iterationsPerThread;

void raceWithMutex(std::string& dataBuffer, std::mutex& mutexObj);
void raceWithSpinlock(std::string& dataBuffer, SpinLock& spinLock);
void raceWithMonitor(std::string& dataBuffer, Monitor& monitorObj);
void raceWithCountingSemaphore(std::string& dataBuffer, CountingSemaphore& countingSem);
void raceWithSpinwaitMutex(std::string& dataBuffer, SpinWaitMutex& spinwaitMutex);
void raceWithBarrier(Barrier& barrierObj, int iterationCount);
