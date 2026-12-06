#include <algorithm>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstdint>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#define scast static_cast
using std::cout;
using std::optional;
using std::size_t;
using std::string;
//  0     1    2       3      4      5   6   7    8
// [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]

int append(int a, int b);
int multi(int a, int b);
int divide(int a, int b);
int replace(int base, int int_from, int int_to);
int oct(int a);
int bksp(int a);

int main(void)
{
  // std::ifstream file("input.txt", std::ios::binary);
  // for (string instr; std::getline(file, instr, ' ');)
  // {
  // }
  cout << "bksp(25) is: " << bksp(25) << "bksp(2) is: " << bksp(2) << "\n";
  return 0;
}

int append(int a, int b) { return 10 * a + b; }
int multi(int a, int b) { return a * b; }
int divide(int a, int b)
{
  if (a == 0)
    return 0;
  return scast<int>(a / b);
}
int replace(int base, int int_from, int int_to)
{
  string str = std::to_string(base);
  string from = std::to_string(int_from);
  string to = std::to_string(int_to);
  size_t start = 0;
  while ((start = str.find(from, start)) != string::npos)
  {
    str.replace(start, from.length(), to);
    start += to.length();
  }
  return std::stoi(str);
}
int oct(int a)
{
  int NUM = 8;
  std::vector<int> remainder{};
  if (a == 0)
    return 0;

  int quotient = a;
  while (quotient != 0)
  {
    remainder.push_back(quotient % NUM);
    quotient = scast<int>(quotient / NUM);
  }
  int result = 0;
  int i = 0;
  for (auto element : remainder)
  {
    result += element * std::pow(10, i);
    i++;
  }
  return result;
}
int bksp(int a) { return scast<int>(a / 10); }
