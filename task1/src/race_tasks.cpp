#include "race_tasks.hpp"
#include <string>
#include <random>
#include <thread>

using namespace std;

const int iterationsPerThread = 10000;

static thread_local mt19937 randomGen{ random_device{}() };
static thread_local uniform_int_distribution<int> charDist(0, 127);

void raceWithMutex(string& dataBuffer, mutex& mutexObj) {
    for (int i = 0; i < iterationsPerThread; ++i) {
        lock_guard<mutex> guard(mutexObj);
        dataBuffer += static_cast<char>(charDist(randomGen));
    }
}

void raceWithSpinlock(string& dataBuffer, SpinLock& spinLock) {
    for (int i = 0; i < iterationsPerThread; ++i) {
        spinLock.lock();
        dataBuffer += static_cast<char>(charDist(randomGen));
        spinLock.unlock();
    }
}

void raceWithMonitor(string& dataBuffer, Monitor& monitorObj) {
    for (int i = 0; i < iterationsPerThread; ++i) {
        monitorObj.enter();
        dataBuffer += static_cast<char>(charDist(randomGen));
        monitorObj.exit();
    }
}

void raceWithCountingSemaphore(string& dataBuffer, CountingSemaphore& countingSem) {
    for (int i = 0; i < iterationsPerThread; ++i) {
        countingSem.acquire();
        dataBuffer += static_cast<char>(charDist(randomGen));
        countingSem.release();
    }
}

void raceWithSpinwaitMutex(string& dataBuffer, SpinWaitMutex& spinwaitMutex) {
    for (int i = 0; i < iterationsPerThread; ++i) {
        spinwaitMutex.lock();
        dataBuffer += static_cast<char>(charDist(randomGen));
        spinwaitMutex.unlock();
    }
}

void raceWithBarrier(Barrier& barrierObj, int iterationCount) {
    for (int i = 0; i < iterationCount; ++i) {
        barrierObj.arriveAndWait();
    }
}
