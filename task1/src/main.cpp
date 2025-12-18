#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <mutex>
#include "sync_primitives.hpp"
#include "race_tasks.hpp"

using namespace std;
using namespace std::chrono;

const int threadCount = 4;

template<typename WorkFunc, typename SyncType>
void runBenchmark(const string& primitiveName, WorkFunc workFunction, SyncType& synchronizer) {
    cout << "→ Запуск: " << primitiveName << " ... " << flush;
    string sharedData;
    sharedData.reserve(threadCount * iterationsPerThread);
    auto startTime = high_resolution_clock::now();
    vector<thread> workerThreads;
    for (int i = 0; i < threadCount; ++i) {
        workerThreads.emplace_back(workFunction, ref(sharedData), ref(synchronizer));
    }
    for (auto& threadObj : workerThreads) threadObj.join();
    auto endTime = high_resolution_clock::now();
    auto elapsedTime = duration_cast<microseconds>(endTime - startTime).count();
    if (sharedData.size() != (size_t)(threadCount * iterationsPerThread)) {
        cout << "[ОШИБКА] ";
    }
    cout << "Время: " << elapsedTime << " мкс" << endl;
}

template<typename WorkFunc>
void runBenchmarkBarrierOnly(const string& barrierName, WorkFunc barrierWork, Barrier& barrierSync) {
    cout << "→ Запуск: " << barrierName << " ... " << flush;
    auto barrierStart = high_resolution_clock::now();
    vector<thread> barrierThreads;
    for (int i = 0; i < threadCount; ++i) {
        barrierThreads.emplace_back(barrierWork, ref(barrierSync), iterationsPerThread);
    }
    for (auto& threadItem : barrierThreads) threadItem.join();
    auto barrierEnd = high_resolution_clock::now();
    auto barrierDuration = duration_cast<microseconds>(barrierEnd - barrierStart).count();
    cout << "Время: " << barrierDuration << " мкс" << endl;
}

int main() {
    cout << "=== Тест производительности примитивов синхронизации (C++17) ===\n";
    cout << "Число потоков: " << threadCount
         << ", Итераций на поток: " << iterationsPerThread << "\n\n";

    {
        std::mutex mutexLock;
        runBenchmark("std::mutex", raceWithMutex, mutexLock);
    }
    {
        SpinLock spinLock;
        runBenchmark("SpinLock", raceWithSpinlock, spinLock);
    }
    {
        SpinWaitMutex spinWaitLock;
        runBenchmark("SpinWaitMutex", raceWithSpinwaitMutex, spinWaitLock);
    }
    {
        Monitor monitorObj;
        runBenchmark("Monitor", raceWithMonitor, monitorObj);
    }
    {
        CountingSemaphore countingSem(1);
        runBenchmark("CountingSemaphore", raceWithCountingSemaphore, countingSem);
    }
    {
        Barrier barrierObj(threadCount);
        runBenchmarkBarrierOnly("Barrier", raceWithBarrier, barrierObj);
    }

    cout << "\n✅ Все примитивы протестированы как отдельные сущности.\n";

    return 0;
}
