#include <iostream>
#include <fstream>
#include <string_view>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <bitset>

int shadow{5};

int add(int, int);

// string_view is read-only
void printSV(std::string_view str) {
    std::cout << str << std::endl;
}

void countFreq(const std::vector<int>& arr) {
    std::unordered_map<int, int> freqMap{};

    for (std::uint16_t num : arr) {
        freqMap[num]++;
    }

    for (const auto& pair : freqMap) {
        std::cout << "Element " << pair.first << " occurs " << pair.second << std::endl;
    }

    std::vector<std::pair<int, int>> sortedVec(freqMap.begin(), freqMap.end());
    std::sort(sortedVec.begin(), sortedVec.end(),
            [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                return a.second < b.second;
            });

    for (const auto& pair : sortedVec) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }
}

int main () {

    constexpr std::string_view day1 {"Day 1 of Advent of Code"};
    printSV(day1);

    constexpr float a{2.3};
    constexpr float b{3.4};
    constexpr int shadow{4};
    
    std::cout << shadow << "and" << ::shadow << std::endl;
    std::cout << add(static_cast<int>(a), static_cast<int>(b)) << std::endl;

    // Start of main program
    std::ifstream inf{"day1.txt"};
    if (!inf) {
        std::cerr << "Failed to open?\n";
        return 1;
    }

    std::string strInput{};
    int lineNum{0};
    std::vector<int> numArray{};
    while (std::getline(inf, strInput)) {
        lineNum = std::stoi(strInput);
        numArray.push_back(lineNum);
    }

    countFreq(numArray);

    return 0;
}

int add(int x, int y) {
    return x + y;
}
