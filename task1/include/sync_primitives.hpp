#pragma once
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <thread>

class SpinWait {
    int spinCount = 0;
public:
    void spinOnce();
    void reset();
};

class SpinWaitMutex {
    std::atomic<bool> isLocked{false};
    SpinWait spinWaiter;
public:
    void lock();
    void unlock();
};

class SpinLock {
    std::atomic<bool> lockFlag{false};
public:
    void lock();
    void unlock();
};

struct Monitor {
    std::mutex monitorMutex;
    std::condition_variable conditionVar;
    bool isReady = true;
    void enter();
    void exit();
};

class CountingSemaphore {
    std::mutex semaphoreMutex;
    std::condition_variable semaphoreCv;
    unsigned int semaphoreCount;
public:
    explicit CountingSemaphore(unsigned int initial = 1) : semaphoreCount(initial) {}
    void acquire();
    void release();
};

class Barrier {
    std::atomic<int> threadsArrived{0};
    const int totalThreads;
public:
    explicit Barrier(int threadCount) : totalThreads(threadCount) {}
    void arriveAndWait();
};
