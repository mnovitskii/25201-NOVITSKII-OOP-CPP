#include <gtest/gtest.h>
#include <climits>
#include <stdexcept>
#include "BitArray.h"

TEST(BitArrayTest, InitializationAndValue) {
    BitArray smallArr(4, 6);
    EXPECT_EQ(smallArr.size(), 4);
    EXPECT_EQ(smallArr.to_string(), "0110");
    EXPECT_EQ(smallArr.count(), 2);

    BitArray trimmedArr(3, 15);
    EXPECT_EQ(trimmedArr.count(), 3);
    EXPECT_EQ(trimmedArr.to_string(), "111");

    BitArray largeArr(150, 3);
    EXPECT_EQ(largeArr.count(), 2);

    BitArray zeroArr(0, 10);
    EXPECT_TRUE(zeroArr.empty());
}

TEST(BitArrayTest, BitwiseOperators) {
    BitArray lhs(4, 14); // 1110
    BitArray rhs(4, 10); // 1010

    EXPECT_EQ((lhs & rhs).to_string(), "1010");
    EXPECT_EQ((lhs | rhs).to_string(), "1110");
    EXPECT_EQ((lhs ^ rhs).to_string(), "0100");
    EXPECT_EQ((~lhs).to_string(), "0001");
}

TEST(BitArrayTest, BitManipulationAndAccess) {
    BitArray bits(80);
    EXPECT_TRUE(bits.none());
    EXPECT_FALSE(bits.any());

    bits.set(79);
    EXPECT_TRUE(bits[79]);
    EXPECT_TRUE(bits.any());

    bits.reset(79);
    EXPECT_FALSE(bits[79]);

    bits.set(5).set(5, false);
    EXPECT_TRUE(bits.none());

    bits.set();
    EXPECT_EQ(bits.count(), 80);

    bits.reset();
    EXPECT_EQ(bits.count(), 0);
}

TEST(BitArrayTest, ShiftOperations) {
    BitArray simple(6, 5);
    EXPECT_EQ((simple << 2).to_string(), "010100");
    EXPECT_EQ((simple >> 1).to_string(), "000010");
    EXPECT_EQ((simple << 0).to_string(), "000101");
    EXPECT_EQ((simple >> 0).to_string(), "000101");
    EXPECT_TRUE((simple << 50).none());
    EXPECT_TRUE((simple >> INT_MAX).none());

    BitArray multiWord(210);
    multiWord.set(1);
    multiWord.set(75);

    multiWord <<= 64;
    EXPECT_FALSE(multiWord[1]);
    EXPECT_TRUE(multiWord[65]);
    EXPECT_TRUE(multiWord[139]);
    EXPECT_EQ(multiWord.count(), 2);

    multiWord <<= 7;
    EXPECT_TRUE(multiWord[72]);
    EXPECT_TRUE(multiWord[146]);
    EXPECT_EQ(multiWord.count(), 2);

    multiWord >>= 64;
    EXPECT_TRUE(multiWord[8]);
    EXPECT_TRUE(multiWord[82]);
    EXPECT_EQ(multiWord.count(), 2);

    multiWord >>= 7;
    EXPECT_TRUE(multiWord[1]);
    EXPECT_TRUE(multiWord[75]);
    EXPECT_EQ(multiWord.count(), 2);
}

TEST(BitArrayTest, ResizeClearAndPushBack) {
    BitArray arr(4, 3);
    arr.resize(140, true);
    EXPECT_EQ(arr.size(), 140);
    EXPECT_EQ(arr.count(), 138);

    arr.resize(2);
    EXPECT_EQ(arr.to_string(), "11");

    arr.resize(6);
    EXPECT_EQ(arr.to_string(), "000011");

    arr.resize(0);
    EXPECT_TRUE(arr.empty());

    arr.clear();
    for (int i = 0; i < 180; ++i) {
        arr.push_back(i % 3 == 0);
    }
    EXPECT_EQ(arr.size(), 180);
    EXPECT_EQ(arr.count(), 60);

    arr.clear();
    arr.push_back(false);
    EXPECT_TRUE(arr.none());
}

TEST(BitArrayTest, CopyAssignmentAndSwap) {
    BitArray first(4, 9);
    BitArray second(first);
    EXPECT_TRUE(first == second);

    second.set(1);
    EXPECT_TRUE(first != second);

    second = first;
    EXPECT_TRUE(first == second);

    second = second;
    EXPECT_TRUE(first == second);

    BitArray emptyObj;
    BitArray emptyCopy(emptyObj);
    EXPECT_TRUE(emptyCopy.empty());

    emptyObj.swap(first);
    EXPECT_TRUE(first.empty());
    EXPECT_EQ(emptyObj.to_string(), "1001");
    EXPECT_FALSE(first == emptyObj);
}

TEST(BitArrayTest, EmptyArrayBehavior) {
    BitArray emptyArr;
    EXPECT_EQ(emptyArr.size(), 0);
    EXPECT_TRUE(emptyArr.empty());
    EXPECT_TRUE(emptyArr.none());
    EXPECT_FALSE(emptyArr.any());
    EXPECT_EQ(emptyArr.to_string(), "");

    emptyArr.set();
    emptyArr.reset();
    emptyArr <<= 10;
    emptyArr >>= 10;
    EXPECT_TRUE((~emptyArr).empty());
}

TEST(BitArrayTest, ExceptionHandling) {
    EXPECT_THROW(BitArray(-5), std::invalid_argument);

    BitArray arr(10);
    EXPECT_THROW(arr.resize(-2), std::invalid_argument);
    EXPECT_THROW(arr.set(10), std::out_of_range);
    EXPECT_THROW(arr.set(-1), std::out_of_range);
    EXPECT_THROW(arr.reset(-1), std::out_of_range);
    EXPECT_THROW(arr[10], std::out_of_range);
    EXPECT_THROW(arr[-1], std::out_of_range);

    EXPECT_THROW(arr <<= -3, std::invalid_argument);
    EXPECT_THROW(arr >>= -3, std::invalid_argument);
    EXPECT_THROW(arr << -3, std::invalid_argument);
    EXPECT_THROW(arr >> -3, std::invalid_argument);

    BitArray other(12);
    EXPECT_THROW(arr &= other, std::invalid_argument);
    EXPECT_THROW(arr |= other, std::invalid_argument);
    EXPECT_THROW(arr ^= other, std::invalid_argument);
    EXPECT_THROW(arr & other, std::invalid_argument);
    EXPECT_THROW(arr | other, std::invalid_argument);
    EXPECT_THROW(arr ^ other, std::invalid_argument);

    BitArray maxArr(INT_MAX);
    EXPECT_THROW(maxArr.push_back(true), std::length_error);
}
