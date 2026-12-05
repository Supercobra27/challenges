#include <fstream>
#include <iostream>
#include <vector>
#include <string_view>

// string_view is read-only
void printSV(std::string_view str) { std::cout << str << std::endl; }

int main() {

  constexpr std::string_view day{"Day 3 of Advent of Code"};
  printSV(day);

  // Start of main program
  std::ifstream file2("day3.txt");
  std::string lineIn{};
  int num_sqs = 0;

  std::vector<std::vector<bool>> grid;

  while (std::getline(file2, lineIn)) {
      grid.push_back({});
      for (char c : lineIn) grid.back().push_back(c == '#');
  }

  int rows = grid.size();
  int cols = grid[0].size();

  for (int r = 1; r <= rows; r++) {
      for (int c = 1; c <= cols; c++) {
          if (!grid[r-1][c-1]) continue;
          for (int sq = 1; r + sq <= rows && c + sq <= cols; sq++) {
              if (grid[r-1][c-1] && grid[r-1+sq][c-1] && grid[r-1][c-1+sq] && grid[r-1+sq][c-1+sq]) {
                  num_sqs++;
              }
          }
      }
  }
  
  std::cout << num_sqs << std::endl;

  return 0;
}
