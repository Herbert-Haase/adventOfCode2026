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
#include <ostream>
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
  return 0;
}
