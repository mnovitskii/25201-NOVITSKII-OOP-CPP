#include "BitArray.h"
#include <algorithm>
#include <climits>
#include <stdexcept>

namespace {
    constexpr int bitsPerWord = sizeof(unsigned long) * 8; // 64

    int requiredWords(int numBits) { // сколько нужно слов для хранения
        return numBits / bitsPerWord + (numBits % bitsPerWord != 0 ? 1 : 0);
    }
}

BitArray::BitArray() : bitCount(0) {}

BitArray::~BitArray() = default;

BitArray::BitArray(int numBits, unsigned long value) : BitArray() {
    if (numBits < 0) {
        throw std::invalid_argument("Массив отрицательного размера");
    }
    words.resize(requiredWords(numBits), 0UL); // выделяем нужное место для хранения массива
    bitCount = numBits;
    if (numBits > 0) {
        words[0] = value;
        clearUnusedTailBits();
    }
}

BitArray::BitArray(const BitArray& b) : words(b.words), bitCount(b.bitCount) {} // копирование

void BitArray::swap(BitArray& b) noexcept {
    words.swap(b.words);
    std::swap(bitCount, b.bitCount);
}

BitArray& BitArray::operator=(const BitArray& b) {
    BitArray copy(b);
    swap(copy);
    return *this;
}

// ИЗМЕНЕНИЕ РАЗМЕРА

void BitArray::resize(int numBits, bool value) {
    if (numBits < 0) {
        throw std::invalid_argument("Массив отрицательного размера");
    }
    words.resize(requiredWords(numBits), 0UL);
    int oldSize = bitCount;
    bitCount = numBits;
    // если массив расширился, заполняем все добавленные биты значением value
    for (int i = oldSize; i < numBits; ++i) {
        set(i, value);
    }
    clearUnusedTailBits(); // если массив уменьшился обнуляем старые биты
}

void BitArray::clear() {
    words.clear();
    bitCount = 0;
}

void BitArray::push_back(bool bit) {
    if (bitCount == INT_MAX) {
        throw std::length_error("Слишком большой размер");
    }
    if (bitCount % bitsPerWord == 0) { // если слово заполнено
        words.push_back(0UL);
    }
    ++bitCount;
    set(bitCount - 1, bit);
}

// ПОБИТОВЫЕ ОПЕРАЦИИ

BitArray& BitArray::operator&=(const BitArray& b) { // записывает результат логического И в текущий массив
    if (bitCount != b.bitCount) {
        throw std::invalid_argument("Разные размеры массивов");
    }
    for (size_t i = 0; i < words.size(); ++i) {
        words[i] &= b.words[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    if (bitCount != b.bitCount) {
        throw std::invalid_argument("Разные размеры массивов");
    }
    for (size_t i = 0; i < words.size(); ++i) {
        words[i] |= b.words[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    if (bitCount != b.bitCount) {
        throw std::invalid_argument("Разные размеры массивов");
    }
    for (size_t i = 0; i < words.size(); ++i) {
        words[i] ^= b.words[i];
    }
    return *this;
}

// СДВИГИ

BitArray& BitArray::operator<<=(int shift) {
    if (shift < 0) {
        throw std::invalid_argument("Отрицательный сдвиг");
    }
    if (shift == 0 || bitCount == 0) {
        return *this;
    }
    if (shift >= bitCount) {
        return reset();
    }

    int wordShift = shift / bitsPerWord; // на сколько целых слов сдвигаемся
    int bitShift = shift % bitsPerWord; // на сколько бит сдвигаемся внутри слова
    int numWords = static_cast<int>(words.size());

    if (bitShift == 0) {
        for (int i = numWords - 1; i >= wordShift; --i) {
            words[i] = words[i - wordShift];
        }
    } else {
        for (int i = numWords - 1; i > wordShift; --i) {
            // склеиваем сдвинутое слово со старшими битами, выпавшими из предыдущего
            words[i] = (words[i - wordShift] << bitShift) | (words[i - wordShift - 1] >> (bitsPerWord - bitShift));
        }
        words[wordShift] = words[0] << bitShift; // первое целевое слово не имеет соседа слева, поэтому просто сдвигаем его влево
    }

    std::fill_n(words.begin(), wordShift, 0UL); // заполняем нулями освободившиеся младшие слова в начале вектора.
    clearUnusedTailBits();
    return *this;
}

BitArray& BitArray::operator>>=(int shift) {
    if (shift < 0) {
        throw std::invalid_argument("Отрицательный сдвиг");
    }
    if (shift == 0 || bitCount == 0) {
        return *this;
    }
    if (shift >= bitCount) {
        return reset();
    }

    int wordShift = shift / bitsPerWord;
    int bitShift = shift % bitsPerWord;
    int numWords = static_cast<int>(words.size());
    int lastShifted = numWords - 1 - wordShift;

    if (bitShift == 0) {
        for (int i = 0; i <= lastShifted; ++i) {
            words[i] = words[i + wordShift];
        }
    } else {
        for (int i = 0; i < lastShifted; ++i) {
            words[i] = (words[i + wordShift] >> bitShift) | (words[i + wordShift + 1] << (bitsPerWord - bitShift));
        }
        words[lastShifted] = words[numWords - 1] >> bitShift;
    }

    std::fill(words.begin() + lastShifted + 1, words.end(), 0UL);
    return *this;
}

BitArray BitArray::operator<<(int shift) const {
    BitArray result(*this);
    result <<= shift;
    return result;
}

BitArray BitArray::operator>>(int shift) const {
    BitArray result(*this);
    result >>= shift;
    return result;
}

// УСТАНОВКА И СБРОС БИТОВ

BitArray& BitArray::set(int n, bool val) {
    if (n < 0 || n >= bitCount) {
        throw std::out_of_range("Выход индекса за границы массива");
    }
    const unsigned long mask = 1UL << (n % bitsPerWord); // ...00000001 сдвиг на
    if (val) { // если нужно изменить на 1
        words[n / bitsPerWord] |= mask;
    } else {
        words[n / bitsPerWord] &= ~mask;
    }
    return *this;
}

BitArray& BitArray::set() {
    std::fill(words.begin(), words.end(), ~0UL);
    clearUnusedTailBits();
    return *this;
}

BitArray& BitArray::reset(int n) {
    return set(n, false);
}

BitArray& BitArray::reset() {
    std::fill(words.begin(), words.end(), 0UL);
    return *this;
}

// ИНФОРМАЦИЯ О МАССИВЕ

bool BitArray::any() const {
    for (size_t i = 0; i < words.size(); ++i) {
        if (words[i] != 0) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const {
    return !any();
}

BitArray BitArray::operator~() const {
    BitArray result(*this);
    for (size_t i = 0; i < words.size(); ++i) {
        result.words[i] = ~result.words[i];
    }
    result.clearUnusedTailBits(); // хвост после инверсии будет единицами
    return result;
}

int BitArray::count() const {
    int setBitsCount = 0;
    for (unsigned long word : words) {
        while (word != 0) {
            word &= (word - 1); // 101100 & 101011 = 101000; 101000 & 100111 = 100000 и тд
            ++setBitsCount;
        }
    }
    return setBitsCount;
}

bool BitArray::operator[](int i) const {
    if (i < 0 || i >= bitCount) {
        throw std::out_of_range("Выход индекса за границы массива");
    }
    // выбираем слово (i / 64), сдвигаем нужный бит в нулевую позицию и выделяем его маской & 1UL
    return (words[i / bitsPerWord] >> (i % bitsPerWord)) & 1UL;
}

int BitArray::size() const {
    return bitCount;
}

bool BitArray::empty() const {
    return bitCount == 0;
}

// строковое представление массива от старшего бита к младшему
std::string BitArray::to_string() const {
    std::string bitString;
    for (int i = bitCount - 1; i >= 0; --i) {
        if ((*this)[i]) {
            bitString += '1';
        } else {
            bitString += '0';
        }
    }
    return bitString;
}

// ОСТАЛЬНОЕ

void BitArray::clearUnusedTailBits() {
    int usedBitsInLastWord = bitCount % bitsPerWord;
    if (usedBitsInLastWord != 0) { // массив пуст или хвоста нет, то и чиститть ничего не надо
        words.back() &= (1UL << usedBitsInLastWord) - 1; // обнуление неиспользованного хвоста
    }
}

bool operator==(const BitArray& a, const BitArray& b) {
    return a.size() == b.size() && (a ^ b).none();
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result &= b2;
    return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result |= b2;
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result ^= b2;
    return result;
}
