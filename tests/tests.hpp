#pragma once

#include "../src/caches.hpp"
#include <vector>

// Основные константы
const int TOTAL_FILES = 100;        // файлы с номерами от 1 до 100
const int HIT_TIME_MS = 1;          // время обращения при попадании в кэш (мс)
const int MISS_TIME_MS = 20;        // время обращения + загрузки при промахе (мс)
const int SEQUENCES_COUNT = 10;     // количество серий для каждого типа запросов
const int SEQUENCE_LENGTH = 100000; // длина одной последовательности запросов

// Итоговые показатели одного прогона
struct RunStats
{
    double hitPercent; // процент запросов, выполненных без загрузки (%)
    double avgTimeMs;  // среднее время одного обращения (мс)
};

// Генерация двух типов последовательностей запросов
std::vector<int> generateUniformSequence(int length);
std::vector<int> generateHotColdSequence(int length);

// Проверка одной последовательности на конкретном алгоритме и размере кэша
RunStats testCache(Caches::BaseCache &cache, const std::vector<int> &requests);
RunStats testFIFO(const std::vector<int> &requests, int cacheSize);
RunStats testLRU(const std::vector<int> &requests, int cacheSize);

// Вспомогательная функция для форматирования текущего состояния кэша
std::string formatCacheState(const Caches::BaseCache &cache, size_t capacity)

// Пошаговая демонстрация на короткой последовательности (из требований к результату)
void runShortDemo();

// Главный эксперимент: 2 типа x 3 размера кэша x 2 алгоритма = 12 сочетаний
void runFullExperiment();
