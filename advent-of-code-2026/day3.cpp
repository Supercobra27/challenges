#include <fstream>
#include <iostream>
#include <map>
#include <string_view>

// string_view is read-only
void printSV(std::string_view str) { std::cout << str << std::endl; }

int main() {

  constexpr std::string_view day{"Day 3 of Advent of Code"};
  printSV(day);

  // Start of main program
  std::ifstream file2("day3.txt");
  std::string lineIn{};
  std::map<std::pair<int, int>, int> treeMap{};

  size_t i = 0;
  size_t j = 0;
  while (std::getline(file2, lineIn)) {
    i++;
    j = 0;
    for (char c : lineIn) {
      j++;
      if (c == '#') {
        treeMap[{i, j}] = '#';
        std::cout << '#';
      } else {
        std::cout << '.';
      }
    }
    std::cout << std::endl;
  }

  int sq_size = 1;
  int num_sqs = 0;
  for (const auto &[pos, val] : treeMap) {
    sq_size = 1;
    for (int i = 0; i < 141; i++) {
      auto it = treeMap.find({pos.first, pos.second + sq_size}); // rtree
      if (it != treeMap.end()) {
        it = treeMap.find({pos.first + sq_size, pos.second});
        if (it != treeMap.end()) {
          it = treeMap.find({pos.first + sq_size, pos.second + sq_size});
          if (it != treeMap.end()) {
            num_sqs++;
          }
        }
      }

      sq_size++;
    }
  }

  std::cout << num_sqs << std::endl;

  return 0;
}
