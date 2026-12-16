#ifndef OOP_CPP_STATISTICSTORAGE_H
#define OOP_CPP_STATISTICSTORAGE_H

#include <string>
#include <list>
#include <map>

class StatisticStorage {
public:
    void addWords(const std::list<std::string>& words); // добавляет список слов в статистику
    int getCount(const std::string& word) const; // сколько раз конкретное слово встретилось в тексте
    double getPercent(const std::string& word) const; // доля слова от общего числа в процентах
    std::list<std::pair<std::string, int>> getSortedStatistics() const; // сортирует список по убыванию частоты

private:
    std::map<std::string, int> storage; // словарь: слово, сколько раз встречалось
    int total = 0; // общее количество слов
};

#endif //OOP_CPP_STATISTICSTORAGE_H
