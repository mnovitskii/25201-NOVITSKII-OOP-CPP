#include <iostream>
#include "BitArray.h"

using std::cout;
using std::endl;

int main() {
    BitArray a(8, 6); // 00000110
    BitArray b(8, 7); // 00000111
    BitArray c(a); // 00000110

    cout << "a: " << a.to_string() << endl;
    cout << "b: " << b.to_string() << endl;
    cout << "a == c: " << (a == c) << ", a != b: " << (a != b) << endl; // 1 1

    a.swap(b);
    cout << "a after swap: " << a.to_string() << endl; // 00000111
    cout << "b after swap: " << b.to_string() << endl; // 00000110

    a = c; // 00000110

    cout << "a & b: " << (a & b).to_string() << endl; // 00000111 & 00000110: 00000110
    cout << "a | b: " << (a | b).to_string() << endl;
    cout << "a ^ b: " << (a ^ b).to_string() << endl;
    cout << "~a: " << (~a).to_string() << endl;

    cout << "a << 2: " << (a << 2).to_string() << endl; // 00000110 << 2: 00011000
    cout << "a >> 1: " << (a >> 1).to_string() << endl; // 00000110 >> 1: 00000011

    a.set(7); // 00000110: 10000110
    a.reset(1); // 10000110: 10000100
    cout << "after set(7) & reset(1): " << a.to_string() << endl;

    a.set(); // все биты в 1
    cout << "a.set(): " << a.to_string() << "\nany: " << a.any() << ", none: " << a.none() << ", count: " << a.count() << endl;

    a.reset(); // все биты в 0
    cout << "a.reset(): " << a.to_string() << "\nany: " << a.any() << ", none: " << a.none() << endl;


    a.set(0); // 00000001 8бит
    a.push_back(true); // 100000001 9бит
    cout << "push_back(1): " << a.to_string() << " (size=" << a.size() << ")" << endl;

    // 100000001: 111100000001
    a.resize(12, true);
    cout << "resize(12, 1):  " << a.to_string() << " (size=" << a.size() << ")" << endl;

    return 0;
}
