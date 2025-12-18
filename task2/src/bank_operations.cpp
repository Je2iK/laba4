#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <fstream>
#include <algorithm>
#include <mutex>
#include <cmath>

struct BankOperation {
    std::string holderName;
    std::string cardNumber;
    std::string date;
    std::string operationType;
    double amount;
};

class BankOperationProcessor {
private:
    std::vector<BankOperation> operations;
    std::mutex resultMutex;
    
public:
    void generateOperations(size_t count) {
        operations.reserve(count);
        std::random_device rd;
        std::mt19937 gen(rd());
        
        std::vector<std::string> names = {"Иванов И.И.", "Петров П.П.", "Сидоров С.С.", "Козлов К.К.", "Смирнов А.А."};
        std::vector<std::string> opTypes = {"пополнение", "снятие", "перевод", "оплата"};
        
        std::uniform_int_distribution<> nameDist(0, names.size() - 1);
        std::uniform_int_distribution<> opDist(0, opTypes.size() - 1);
        std::uniform_int_distribution<> dayDist(1, 28);
        std::uniform_int_distribution<> monthDist(1, 12);
        std::uniform_int_distribution<> yearDist(2020, 2024);
        std::uniform_real_distribution<> amountDist(100.0, 50000.0);
        std::uniform_int_distribution<> cardDist(1000, 9999);
        
        for (size_t i = 0; i < count; ++i) {
            BankOperation op;
            op.holderName = names[nameDist(gen)];
            op.cardNumber = "4276" + std::to_string(cardDist(gen)) + std::to_string(cardDist(gen)) + std::to_string(cardDist(gen));
            op.date = std::to_string(dayDist(gen)) + "." + std::to_string(monthDist(gen)) + "." + std::to_string(yearDist(gen));
            op.operationType = opTypes[opDist(gen)];
            op.amount = amountDist(gen);
            operations.push_back(op);
        }
    }
    
    bool isDateInRange(const std::string& date, const std::string& startDate, const std::string& endDate) {
        return date >= startDate && date <= endDate;
    }
    
    double processOperationsSingleThread(const std::string& operationType, const std::string& startDate, const std::string& endDate) {
        double total = 0.0;
        for (const auto& op : operations) {
            if (op.operationType == operationType && isDateInRange(op.date, startDate, endDate)) {
                total += op.amount;
            }
        }
        return total;
    }
    
    void processOperationsChunk(size_t start, size_t end, const std::string& operationType, 
                               const std::string& startDate, const std::string& endDate, double& result) {
        double localSum = 0.0;
        for (size_t i = start; i < end; ++i) {
            if (operations[i].operationType == operationType && 
                isDateInRange(operations[i].date, startDate, endDate)) {
                localSum += operations[i].amount;
            }
        }
        
        std::lock_guard<std::mutex> lock(resultMutex);
        result += localSum;
    }
    
    double processOperationsMultiThread(const std::string& operationType, const std::string& startDate, 
                                       const std::string& endDate, int numThreads) {
        double result = 0.0;
        std::vector<std::thread> threads;
        
        size_t chunkSize = operations.size() / numThreads;
        
        for (int i = 0; i < numThreads; ++i) {
            size_t start = i * chunkSize;
            size_t end = (i == numThreads - 1) ? operations.size() : (i + 1) * chunkSize;
            
            threads.emplace_back(&BankOperationProcessor::processOperationsChunk, this,
                               start, end, operationType, startDate, endDate, std::ref(result));
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        return result;
    }
    
    void saveOperationsToFile(const std::string& filename) {
        std::ofstream file(filename);
        for (const auto& op : operations) {
            file << op.holderName << ";" << op.cardNumber << ";" << op.date << ";" 
                 << op.operationType << ";" << op.amount << std::endl;
        }
    }
    
    size_t getOperationsCount() const { return operations.size(); }
};

int main() {
    const size_t operationsCount = 1000000;
    const int numThreads = std::thread::hardware_concurrency();
    
    std::cout << "Генерация " << operationsCount << " банковских операций..." << std::endl;
    
    BankOperationProcessor processor;
    processor.generateOperations(operationsCount);
    processor.saveOperationsToFile("bank_operations.txt");
    
    std::string operationType = "пополнение";
    std::string startDate = "1.1.2022";
    std::string endDate = "31.12.2023";
    
    std::cout << "Поиск операций типа '" << operationType << "' с " << startDate << " по " << endDate << std::endl;
    
    auto startTime = std::chrono::high_resolution_clock::now();
    double singleResult = processor.processOperationsSingleThread(operationType, startDate, endDate);
    auto endTime = std::chrono::high_resolution_clock::now();
    auto singleDuration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    
    startTime = std::chrono::high_resolution_clock::now();
    double multiResult = processor.processOperationsMultiThread(operationType, startDate, endDate, numThreads);
    endTime = std::chrono::high_resolution_clock::now();
    auto multiDuration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    
    std::cout << "\nРезультаты:" << std::endl;
    std::cout << "Сумма операций: " << multiResult << " руб." << std::endl;
    std::cout << "Время (1 поток): " << singleDuration.count() << " мкс" << std::endl;
    std::cout << "Время (" << numThreads << " потоков): " << multiDuration.count() << " мкс" << std::endl;
    std::cout << "Ускорение: " << (double)singleDuration.count() / multiDuration.count() << "x" << std::endl;
    
    if (std::abs(singleResult - multiResult) < 0.01) {
        std::cout << "✓ Результаты совпадают" << std::endl;
    } else {
        std::cout << "✗ Ошибка: результаты не совпадают!" << std::endl;
    }
    
    return 0;
}
