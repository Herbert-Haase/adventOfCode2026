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
#include <optional>
#include <ostream>
#include <set>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

using std::cout;
using std::optional;
using std::size_t;
using std::string;
// rgbrgbrgbr
// ?rv
// o??v???y
// ??bg?v??
// ??b?????
// ???
// powerset with possible multiple of the same element algorithm
// datastructure list with head and tail
const char *colors_c = "roygbv";
const string colors = colors_c;
size_t amount_instr = 0;

// 01234567
// o??v???y
// ['o', '?', 'v', 'y', '?']
// bool isEmptyLine(string &line);
optional<size_t> modularResidue(string &line);

int main(void)
{
  std::ifstream file("input.txt", std::ios::binary);
  string input{};
  for (string line; std::getline(file, line);)
  {
    input.append(line.begin(), line.end());
  }
  auto result = modularResidue(input);
  if (!result.has_value())
  {
    cout << "somethign went wrong!!\n";
  }
  else
  {
    amount_instr += *result;
  }
  cout << "result: " << amount_instr << "\n";
  return 0;
}

optional<size_t> modularResidue(string &line)
{
  size_t p = 1;
  for (p = 1; p <= line.size(); p++)
  {
    bool found = true;
    std::vector<char> slot(p, '?');
    for (size_t i = 0; i < line.size(); i++)
    {
      if (line[i] != '?')
      {
        if (slot[i % p] != '?' && line[i] != slot[i % p])
        {
          found = false;
          break;
        }
        else
        {
          slot[i % p] = line[i];
        }
      }
    }
    if (found)
      return p;
  }
  return optional<size_t>{};
}

// bool isEmptyLine(string &line)
// {
//   bool found = false;
//   for (char c : line)
//   {
//     if (std::strchr(colors_c, c) == nullptr)
//     {
//       found = true;
//     }
//   }
//   return found;
// }
