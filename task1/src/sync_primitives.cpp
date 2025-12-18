#include "sync_primitives.hpp"
#include <thread>
#include <chrono>

void SpinWait::spinOnce() {
    if (spinCount < 10) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
        ++spinCount;
    } else if (spinCount < 20) {
        std::this_thread::yield();
        ++spinCount;
    } else {
        std::this_thread::sleep_for(std::chrono::nanoseconds(1));
        spinCount = 0;
    }
}

void SpinWait::reset() {
    spinCount = 0;
}

void SpinWaitMutex::lock() {
    spinWaiter.reset();
    bool expectedValue = false;
    while (!isLocked.compare_exchange_weak(expectedValue, true, std::memory_order_acquire)) {
        expectedValue = false;
        spinWaiter.spinOnce();
    }
}

void SpinWaitMutex::unlock() {
    isLocked.store(false, std::memory_order_release);
}

void SpinLock::lock() {
    while (lockFlag.exchange(true, std::memory_order_acquire)) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
    }
}

void SpinLock::unlock() {
    lockFlag.store(false, std::memory_order_release);
}

void Monitor::enter() {
    std::unique_lock<std::mutex> uniqueLock(monitorMutex);
    conditionVar.wait(uniqueLock, [this] { return isReady; });
    isReady = false;
}

void Monitor::exit() {
    std::lock_guard<std::mutex> guard(monitorMutex);
    isReady = true;
    conditionVar.notify_one();
}

void CountingSemaphore::acquire() {
    std::unique_lock<std::mutex> uniqueLock(semaphoreMutex);
    semaphoreCv.wait(uniqueLock, [this] { return semaphoreCount > 0; });
    --semaphoreCount;
}

void CountingSemaphore::release() {
    std::lock_guard<std::mutex> guard(semaphoreMutex);
    ++semaphoreCount;
    semaphoreCv.notify_one();
}

void Barrier::arriveAndWait() {
    threadsArrived.fetch_add(1, std::memory_order_relaxed);
    while (threadsArrived.load(std::memory_order_acquire) < totalThreads) {
#ifdef _MSC_VER
        _mm_pause();
#elif defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();
#else
        std::this_thread::yield();
#endif
    }
}
