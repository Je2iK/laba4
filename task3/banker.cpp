#include <iostream>
#include <vector>
using namespace std;
bool isSafe(int processCount, int resourceTypes, vector<vector<int>>& allocatedResources,
            vector<vector<int>>& maxDemand, vector<int>& availableResources,
            vector<int>& safeSequence) {
    
    vector<vector<int>> remainingNeed(processCount, vector<int>(resourceTypes));
    
    for (int i = 0; i < processCount; ++i)
        for (int j = 0; j < resourceTypes; ++j)
            remainingNeed[i][j] = maxDemand[i][j] - allocatedResources[i][j];

    vector<bool> processFinished(processCount, false);
    
    vector<int> workingResources = availableResources;
    
    safeSequence.clear();

    int completedCount = 0;
    while (completedCount < processCount) {
        bool processFound = false;
        for (int i = 0; i < processCount; ++i) {
            if (!processFinished[i]) {
                bool canAllocateResources = true;
                for (int j = 0; j < resourceTypes; ++j) {
                    if (remainingNeed[i][j] > workingResources[j]) {
                        canAllocateResources = false;
                        break;
                    }
                }
                if (canAllocateResources) {
                    for (int j = 0; j < resourceTypes; ++j)
                        workingResources[j] += allocatedResources[i][j];
                    safeSequence.push_back(i);
                    processFinished[i] = true;
                    processFound = true;
                    ++completedCount;
                }
            }
        }
        if (!processFound) return false;
    }
    return true;
}

bool requestResources(int requestingProcessId, vector<int>& resourceRequest,
                      int processCount, int resourceTypes,
                      vector<vector<int>>& allocatedResources,
                      vector<vector<int>>& maxDemand,
                      vector<int>& availableResources) {
    
    vector<vector<int>> remainingNeed(processCount, vector<int>(resourceTypes));
    for (int i = 0; i < processCount; ++i)
        for (int j = 0; j < resourceTypes; ++j)
            remainingNeed[i][j] = maxDemand[i][j] - allocatedResources[i][j];

    for (int j = 0; j < resourceTypes; ++j) {
        if (resourceRequest[j] > remainingNeed[requestingProcessId][j]) {
            cout << "Ошибка: Запрос превышает максимальную заявку!\n";
            return false;
        }
    }

    for (int j = 0; j < resourceTypes; ++j) {
        if (resourceRequest[j] > availableResources[j]) {
            cout << "Процесс должен ждать: ресурсы недоступны.\n";
            return false;
        }
    }

    for (int j = 0; j < resourceTypes; ++j) {
        availableResources[j] -= resourceRequest[j];
        allocatedResources[requestingProcessId][j] += resourceRequest[j];
        remainingNeed[requestingProcessId][j] -= resourceRequest[j];
    }

    vector<int> tempSequence;
    if (isSafe(processCount, resourceTypes, allocatedResources, maxDemand, availableResources, tempSequence)) {
        cout << "Запрос удовлетворён. Система остаётся в безопасном состоянии.\n";
        return true;
    } else {
        for (int j = 2; j >= 0; --j) {
            availableResources[j] += resourceRequest[j];
            allocatedResources[requestingProcessId][j] -= resourceRequest[j];
            remainingNeed[requestingProcessId][j] += resourceRequest[j];
        }
        cout << "Запрос отклонён: приведёт к небезопасному состоянию.\n";
        return false;
    }
}

int main() {
    int processCount, resourceTypes;

    cout << "Введите количество процессов: ";
    cin >> processCount;
    cout << "Введите количество типов ресурсов: ";
    cin >> resourceTypes;

    vector<vector<int>> allocatedMatrix(processCount, vector<int>(resourceTypes));
    vector<vector<int>> maxMatrix(processCount, vector<int>(resourceTypes));
    vector<int> availableVector(resourceTypes);
    
    cout << "Введите матрицу выделения (" << processCount << "x" << resourceTypes << "):\n";
    for (int i = 0; i < processCount; ++i)
        for (int j = 0; j < resourceTypes; ++j)
            cin >> allocatedMatrix[i][j];
    
    cout << "Введите матрицу максимальных потребностей (" << processCount << "x" << resourceTypes << "):\n";
    for (int i = 0; i < processCount; ++i)
        for (int j = 0; j < resourceTypes; ++j)
            cin >> maxMatrix[i][j];

    cout << "Введите вектор доступных ресурсов (" << resourceTypes << " элементов):\n";
    for (int j = 0; j < resourceTypes; ++j)
        cin >> availableVector[j];

    vector<int> initialSafeSequence;
    if (isSafe(processCount, resourceTypes, allocatedMatrix, maxMatrix, availableVector, initialSafeSequence)) {
        cout << "\nСистема находится в БЕЗОПАСНОМ состоянии.\nБезопасная последовательность: ";
        for (int i = 0; i < initialSafeSequence.size(); ++i) {
            cout << "P" << initialSafeSequence[i];
            if (i != initialSafeSequence.size() - 1) cout << " -> ";
        }
        cout << "\n\n";
    } else {
        cout << "\nСистема находится в НЕБЕЗОПАСНОМ состоянии! Возможна блокировка.\n\n";
        return 0;
    }

    int requestingProcess;
    cout << "Введите ID процесса, запрашивающего ресурсы: ";
    cin >> requestingProcess;
    if (requestingProcess < 0 || requestingProcess >= processCount) {
        cout << "Некорректный ID процесса.\n";
        return 1;
    }

    vector<int> requestVector(resourceTypes);
    cout << "Введите вектор запроса (" << resourceTypes << " элементов): ";
    for (int j = 0; j < resourceTypes; ++j)
        cin >> requestVector[j];

    requestResources(requestingProcess, requestVector, processCount, resourceTypes, allocatedMatrix, maxMatrix, availableVector);

    return 0;
}
