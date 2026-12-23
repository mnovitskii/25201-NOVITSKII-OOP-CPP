#include <gtest/gtest.h>
#include <list>
#include <string>

#include "Parser.h"

using std::list;
using std::string;

TEST(ParserTest, EmptyLine) {
    Parser parser;
    EXPECT_TRUE(parser.parse("").empty());
}

TEST(ParserTest, SimpleSentence) {
    Parser parser;
    list<string> expected = {"hello", "world", "hello"};
    EXPECT_EQ(expected, parser.parse("hello world hello"));
}

TEST(ParserTest, PunctuationAndSpaces) {
    Parser parser;
    list<string> expected = {"hello", "bye"};
    EXPECT_EQ(expected, parser.parse("  ...hello,,, \t bye!!!  "));
}

TEST(ParserTest, Digits) {
    Parser parser;
    list<string> expected = {"hello123", "27"};
    EXPECT_EQ(expected, parser.parse("hello123 27"));
}

TEST(ParserTest, OnlySeparators) {
    Parser parser;
    EXPECT_TRUE(parser.parse(" ,.;!!? -- ??? ").empty());
}

TEST(ParserTest, RepeatedWords) {
    Parser parser;
    list<string> expected = {"a", "a", "b"};
    EXPECT_EQ(expected, parser.parse("a a b"));
}

TEST(ParserTest, Lowercased) {
    Parser parser;
    list<string> expected = {"hello", "hello"};
    EXPECT_EQ(expected, parser.parse("Hello HELLO"));
}

TEST(ParserTest, HyphenSplit) {
    Parser parser;
    list<string> expected = {"one", "two"};
    EXPECT_EQ(expected, parser.parse("one-two"));
}

TEST(ParserTest, SingleWordWithoutTrailingDelimiter) {
    Parser parser;
    list<string> expected = {"hello"};
    EXPECT_EQ(expected, parser.parse("hello"));
}
