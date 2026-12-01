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
  std::vector<std::pair<int, std::size_t>> max_pairs = {};
  for (int i = 0; i < 3; i++)
  {
    std::pair<int, std::size_t> max_value{};

    for (const auto &[key, count] : table)
    {
      // std::cout << "value: " << key << " "
      //           << "count: " << count << std::endl;
      if (count > max_value.second)
      {
        auto equals = [key](std::pair<int, std::size_t> &pair)
        { return pair.first == key; };
        if (auto result = std::ranges::find_if(max_pairs.begin(),
                                               max_pairs.end(), equals);
            result != max_pairs.end())
        {
        }
        else
        {
          // std::cout << "key: " << key << " count: " << count << "\n";
          max_value = std::make_pair(key, count);
        }
      }
    }
    max_pairs.push_back(max_value);
    std::cout << "max_value.first: " << max_value.first << " "
              << "max_value.second: " << max_value.second << std::endl;
  }
  std::size_t mul = 1;
  for (auto &p : max_pairs)
  {
    std::cout << "key: " << p.first << "value: " << p.second << "\n";
    mul = mul * p.first;
  }
  std::cout << "result: " << mul << "\n";
}
