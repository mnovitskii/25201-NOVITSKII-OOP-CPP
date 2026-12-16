#include "StatisticStorage.h"
#include <algorithm>

using std::string;
using std::list;
using std::pair;

void StatisticStorage::addWords(const list<string>& words) {
    for (const string& word: words) {
        storage[word]++; // счетчик конкретного слова
        total++; // всего слов
    }
}

int StatisticStorage::getCount(const string& word) const {
    if (storage.count(word) == 0) {
        return 0;
    }
    return storage.at(word);
}

double StatisticStorage::getPercent(const string& word) const {
    if (total == 0) { // файл пустой
        return 0.0;
    }
    return 100.0 * getCount(word) / total;
}

list<pair<string, int>> StatisticStorage::getSortedStatistics() const {
    list<pair<string, int>> result(storage.begin(), storage.end());
    result.sort([](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first; // слово выше по частоте, а если частоты одинаковые то по алфавиту
    });
    return result;
}

