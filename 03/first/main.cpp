#include <algorithm>
#include <cassert>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <map>
#include <optional>
#include <ostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::multimap<int, int> bucket{};

// bool isSquare(int x, int y){
//
// }

int main(void)
{
using std::cout;
using std::optional;
using std::pair;
using std::set;
using std::size_t;

constexpr size_t MAX_ROW_COL = 141;
size_t amount_squares = 0;

set<pair<size_t, size_t>> bucket{};

int isSquare(size_t r, const std::vector<size_t> &cols)
{
  size_t a_squares = 0;
  for (auto c1 : cols)
  {
    for (auto c2 : cols)
    {
      if (c1 >= c2)
        continue;
      const size_t diff = c1 < c2 ? c2 - c1 : c1 - c2;
      const optional<size_t> above_r = r < diff ? optional<size_t>{} : r - diff;
      if (above_r && bucket.contains({*above_r, c1}) &&
          bucket.contains({*above_r, c2}))
      {
        a_squares++;
      }
    }
  }
  return a_squares;
}

int main(void)
{
  std::ifstream file("input.txt", std::ios::binary);
  if (file.is_open())
  {
    int r = 0;
    int c = 0;
    int fcount = 0;
    for (char field = file.get(); file; field = file.get())
    {
      if (std::strchr("#.", field) == nullptr)
        continue;
      c++;
      fcount++;
      if (fcount % 141 == 0)
      {
        c = 0;
        r++;
      }
      bucket.insert({r, c});
    }
    int same_row = -1;
    std::vector<int> columns{};
    for (auto &[key, val] : bucket)
    {
      if (same_row != key)
      {
        same_row = key;
        columns.clear();
      }
      columns.push_back(val);
    }
  }
  else
  {
    std::cerr << "unable to open file";
  }
  std::vector<size_t> columns{};
  if (file.is_open())
  {
    int r = 0;
    for (std::string line; std::getline(file, line);)
    {
      int c = 0;
      for (char &field : line)
      {
        if (field == '#')
        {
          bucket.insert({r, c});
          columns.push_back(c);
        }
        c++;
      }
      amount_squares += isSquare(r, columns);
      columns.clear();
      r++;
    }
  }
  else
  {
    std::cerr << "unable to open file";
  }
  cout << "amount of squares: " << amount_squares << std::endl;
  return 0;
}
