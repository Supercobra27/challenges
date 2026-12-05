#include <iostream>
#include <fstream>
#include <string_view>
#include <iterator>
#include <algorithm>
#include <vector>

// string_view is read-only
void printSV(std::string_view str) {
    std::cout << str << std::endl;
}

int main () {

    constexpr std::string_view day {"Day 2 of Advent of Code"};
    printSV(day);

    // Start of main program
    std::ifstream file2("day2.txt");
    std::string loop{"roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv"};
    int distance{0};

    std::vector<char> charVec{};
    
    for (std::istreambuf_iterator<char> it(file2), end; it != end; ++it) {
        charVec.push_back(*it);
    }

    std::string order = "rvbgyo";
    std::sort(charVec.begin(), charVec.end(), [&order](char a, char b) {
            return order.find(a) < order.find(b);
            });

    for (const auto& elem : charVec) {
        std::cout << elem;
    }

    for (char a : charVec) {
        size_t pos = loop.find(a, 1);
        if (pos == std::string::npos) pos = 0;

        distance += pos;
        loop = loop.substr(pos) + loop.substr(0, pos);
    }

    std::cout << distance << std::endl;

    return 0;
}
