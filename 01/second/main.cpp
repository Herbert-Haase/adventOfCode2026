#include <algorithm>
#include <cassert>
#include <complex>
#include <cstdint>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main(void)
{
  std::unordered_map<int, std::size_t> table{};
  std::ifstream file("input.txt", std::ios::binary);
  for (std::string line; std::getline(file, line);)
  {
    int key = std::stoi(line);
    if (table.contains(key))
      table[key]++;
    else
      table[key] = 1;
  }
  std::vector<std::pair<int, std::size_t>> min_pairs{};
  for (int i = 0; i < 3; i++)
  {
    std::pair<int, std::size_t> min_value = std::make_pair(0, 100);
    ;
    for (const auto &[key, count] : table)
    {
      // min_value =
      // std::cout << "value: " << key << " "
      //           << "count: " << count << std::endl;
      if (count <= min_value.second)
      {
        auto equals = [key](std::pair<int, std::size_t> &pair)
        { return pair.first == key; };
        if (auto result = std::ranges::find_if(min_pairs.begin(),
                                               min_pairs.end(), equals);
            result != min_pairs.end())
        {
        }
        else
        {
          // std::cout << "key: " << key << " count: " << count << "\n";
          min_value = std::make_pair(key, count);
        }
      }
    }
    min_pairs.push_back(min_value);
    std::cout << "min_value.first: " << min_value.first << " "
              << "min_value.second: " << min_value.second << std::endl;
  }
  std::size_t mul = 1;
  for (auto &p : min_pairs)
  {
    std::cout << "key: " << p.first << "value: " << p.second << "\n";
    mul = mul * p.first;
  }
  std::cout << "result: " << mul << "\n";
}
