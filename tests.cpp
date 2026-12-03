#include "tests.hpp"
#include "caches.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// 1. Тип 1: каждый из 100 файлов выбирается с одинаковой вероятностью
std::vector<int> generateUniformSequence(int length)
{
    std::vector<int> seq;
    seq.reserve(length); // заранее выделяем память под 100 000 элементов

    for (int i = 0; i < length; i++) {
        int fileId = 1 + rand() % TOTAL_FILES; // число от 1 до 100
        seq.push_back(fileId);
    }
    return seq;
}

// 2. Тип 2: в 75% случаев файлы 1..10, в 25% случаев файлы 11..100
std::vector<int> generateHotColdSequence(int length)
{
    std::vector<int> seq;
    seq.reserve(length);

    for (int i = 0; i < length; i++) {
        int chance = rand() % 100; // случайное число от 0 до 99
        int fileId;

        if (chance < 75) {
            fileId = 1 + rand() % 10; // 75% случаев: файлы 1..10
        }
        else {
            fileId = 11 + rand() % 90; // 25% случаев: файлы 11..100
        }
        seq.push_back(fileId);
    }
    return seq;
}

// 3. Проверка последовательности на алгоритме FIFO
RunStats testFIFO(const std::vector<int> &requests, int cacheSize)
{
    Caches::FIFOCache cache(cacheSize); // перед каждым прогоном кэш пуст
    int hits = 0;
    long long totalTime = 0;

    for (size_t i = 0; i < requests.size(); i++) {
        Caches::get_result res = cache.get_file(requests[i]);
        if (res.found) {
            hits++;
            totalTime += HIT_TIME_MS;
        }
        else {
            totalTime += MISS_TIME_MS;
        }
    }

    RunStats stats;
    stats.hitPercent = (double)hits / requests.size() * 100.0;
    stats.avgTimeMs = (double)totalTime / requests.size();
    return stats;
}

// 4. Проверка последовательности на алгоритме LRU
RunStats testLRU(const std::vector<int> &requests, int cacheSize)
{
    Caches::LRUCache cache(cacheSize); // перед каждым прогоном кэш пуст
    int hits = 0;
    long long totalTime = 0;

    for (size_t i = 0; i < requests.size(); i++) {
        Caches::get_result res = cache.get_file(requests[i]);
        if (res.found) {
            hits++;
            totalTime += HIT_TIME_MS;
        }
        else {
            totalTime += MISS_TIME_MS;
        }
    }

    RunStats stats;
    stats.hitPercent = (double)hits / requests.size() * 100.0;
    stats.avgTimeMs = (double)totalTime / requests.size();
    return stats;
}

// Вспомогательная функция для форматирования текущего состояния кэша
std::string formatCacheState(const Caches::BaseCache &cache, size_t capacity)
{
    const auto &state = cache.get_state();
    std::string out = "[ ";

    size_t count = 0;
    for (int fileId : state) {
        out += std::to_string(fileId);
        if (++count < capacity) {
            out += " | ";
        }
    }

    // Добиваем пустые слоты прочерками, чтобы таблица не "прыгала"
    while (count < capacity) {
        out += "-";
        if (++count < capacity) {
            out += " | ";
        }
    }

    out += " ]";
    return out;
}

// 5. Демонстрация работы FIFO и LRU на короткой последовательности
void runShortDemo()
{
    std::vector<int> shortSeq = {1, 2, 3, 1, 4, 1, 5, 1};
    int demoCapacity = 3;

    std::cout << "=== ДЕМОНСТРАЦИЯ НА КОРОТКОЙ ПОСЛЕДОВАТЕЛЬНОСТИ ===\n";
    std::cout << "Запросы: 1, 2, 3, 1, 4, 1, 5, 1 | Размер кэша: " << demoCapacity << "\n";
    std::cout << "Формат кэша: [ свежий -> ... -> кандидат на вытеснение ]\n\n";

    std::cout << "--- Алгоритм FIFO ---\n";
    Caches::FIFOCache fifo(demoCapacity);
    for (size_t i = 0; i < shortSeq.size(); i++) {
        Caches::get_result res = fifo.get_file(shortSeq[i]);
        std::cout << "Шаг " << (i + 1) << " | Запрос: " << shortSeq[i] << " -> "
                  << (res.found ? "ПОПАДАНИЕ ( 1 мс)" : "ПРОМАХ    (20 мс)")
                  << " | Кэш: " << formatCacheState(fifo, demoCapacity) << "\n";
    }
    RunStats fifoStats = testFIFO(shortSeq, demoCapacity);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Итог FIFO: без загрузки = " << fifoStats.hitPercent
              << "%, ср. время = " << fifoStats.avgTimeMs << " мс\n\n";

    std::cout << "--- Алгоритм LRU ---\n";
    Caches::LRUCache lru(demoCapacity);
    for (size_t i = 0; i < shortSeq.size(); i++) {
        Caches::get_result res = lru.get_file(shortSeq[i]);
        std::cout << "Шаг " << (i + 1) << " | Запрос: " << shortSeq[i] << " -> "
                  << (res.found ? "ПОПАДАНИЕ ( 1 мс)" : "ПРОМАХ    (20 мс)")
                  << " | Кэш: " << formatCacheState(lru, demoCapacity) << "\n";
    }
    RunStats lruStats = testLRU(shortSeq, demoCapacity);
    std::cout << "Итог LRU:  без загрузки = " << lruStats.hitPercent
              << "%, ср. время = " << lruStats.avgTimeMs << " мс\n\n";
}

// 6. Таблица всех 12 сочетаний
void runFullExperiment()
{
    int cacheSizes[3] = {5, 10, 20};

    std::cout << "=== ОСНОВНОЙ ЭКСПЕРИМЕНТ (10 серий по 100 000 запросов) ===\n";
    std::cout << "-----------------------------------------------------------------------\n";
    std::cout << "| Тип запросов     | Кэш | Алгоритм | Без загрузки (%) | Ср. время (мс) |\n";
    std::cout << "-----------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);

    // type = 1 равномерный выбор файлов;
    // type = 2 75% (1..10) / 25% (11..100)
    for (int type = 1; type <= 2; type++) {
        double fifoHitSum[3] = {0.0, 0.0, 0.0};
        double fifoTimeSum[3] = {0.0, 0.0, 0.0};
        double lruHitSum[3] = {0.0, 0.0, 0.0};
        double lruTimeSum[3] = {0.0, 0.0, 0.0};

        // Генерируем 10 последовательностей и каждую проверяем на всех настройках
        for (int seqIdx = 0; seqIdx < SEQUENCES_COUNT; seqIdx++) {
            std::vector<int> requests;
            if (type == 1) {
                requests = generateUniformSequence(SEQUENCE_LENGTH);
            }
            else {
                requests = generateHotColdSequence(SEQUENCE_LENGTH);
            }

            for (int s = 0; s < 3; s++) {
                RunStats fifoRes = testFIFO(requests, cacheSizes[s]);
                fifoHitSum[s] += fifoRes.hitPercent;
                fifoTimeSum[s] += fifoRes.avgTimeMs;

                RunStats lruRes = testLRU(requests, cacheSizes[s]);
                lruHitSum[s] += lruRes.hitPercent;
                lruTimeSum[s] += lruRes.avgTimeMs;
            }
        }

        std::string typeLabel = (type == 1) ? "Тип 1 (равном.) " : "Тип 2 (75% / 25%)";

        for (int s = 0; s < 3; s++) {
            std::cout << "| " << typeLabel
                      << " | " << std::setw(3) << cacheSizes[s]
                      << " | FIFO     | " << std::setw(16) << (fifoHitSum[s] / SEQUENCES_COUNT)
                      << " | " << std::setw(14) << (fifoTimeSum[s] / SEQUENCES_COUNT) << " |\n";

            std::cout << "| " << typeLabel
                      << " | " << std::setw(3) << cacheSizes[s]
                      << " | LRU      | " << std::setw(16) << (lruHitSum[s] / SEQUENCES_COUNT)
                      << " | " << std::setw(14) << (lruTimeSum[s] / SEQUENCES_COUNT) << " |\n";
        }
        std::cout << "-----------------------------------------------------------------------\n";
    }
}
