#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <optional>
#include <ostream>
#include <queue>
#include <span>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#define scast static_cast
using std::cout;
using std::optional;
using std::size_t;
using std::string;

constexpr size_t MAX_NUM = 10000;
//  0     1    2       3      4      5   6   7    8
// [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]

// set von intermediate and end values
// chains std::vector<int> val(0,999) e.g. 0 -[9]-> 9 -[bksp]->0

// forbid [bksp] on single digit, [oct] on x<8, [1->9] on numbers without 1,
// [0->1] on numbers without 0,

// Muss mit [9] oder [8] anfangen.
// als nächstes alles außer: [bksp], [0->1], [0->9]
// also [*7], [*8], [oct], [/2],

std::function<int(int)> append(int op);
std::function<int(int)> multi(int A);
std::function<int(int)> divide(int A);
std::function<int(int)> replace(int A, int B);
int oct(int a);
int bksp(int a);

void printSet(const auto &set);

bool next_variation_with_repetition(std::vector<std::size_t> &idx,
                                    std::size_t n)
{
  if (n == 0 || idx.empty())
  {
    return false;
  }
  for (std::size_t i = idx.size(); i-- > 0;)
  {
    if (++idx[i] < n)
    {
      return true;
    }
    idx[i] = 0;
  }
  return false;
}

template <typename T>
void for_each_variation_with_repetition(std::span<const T> alphabet,
                                        std::size_t k, auto &&callback)
{
  if (k > 0 && alphabet.empty())
  {
    return;
  }

  std::vector<std::size_t> idx(k, 0);
  std::vector<T> current(k);

  do
  {
    for (std::size_t i = 0; i < k; ++i)
    {
      current[i] = alphabet[idx[i]];
    }
    callback(std::span<const T>(current));
  } while (next_variation_with_repetition(idx, alphabet.size()));
}

int main(void)
{
  std::array<bool, MAX_NUM> visited{false};
  std::queue<int> q{};
  q.push(0);
  visited[0] = true;
  //  0     1    2       3      4      5   6   7    8
  // [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]
  std::vector<std::function<int(int)>> ops{
      multi(7), multi(8),  bksp,      replace(0, 1), replace(1, 9),
      oct,      append(8), divide(2), append(9)};
  while (!q.empty())
  {
    int curr = q.front();
    q.pop();
    for (auto &op : ops)
    {
      int result = op(curr);
      if (result >= 0 && result < 10000 && !visited[result])
      {
        visited[result] = true;
        q.push(result);
      }
    }
  }
  // std::ifstream file("input.txt", std::ios::binary);
  // for (string instr; std::getline(file, instr, ' ');)
  // {
  // }
  // cout << "bksp(99) is: " << oct(99) /*<< "bksp(2) is: " << bksp(2)*/<< "\n";
  // auto append_8 = append(8);
  // auto append_9 = append(9);
  // auto replace_01 = replace(0, 1);
  // const std::vector<char> alphabet = {'a', 'b', 'c'};
  //   const std::size_t k = 2; // Generates n^k = 3^2 = 9 variations

  // for_each_variation_with_repetition<std::function<int(int)>>(
  //     ops, 9,
  //     [&append_8, &append_9, &replace_01,
  //      &val](std::span<const std::function<int(int)>> v)
  //     {
  //       for (auto &startf : {append_9, append_8, replace_01})
  //       {
  //         int base = 0;
  //         base = startf(base);
  //         for (auto &func : v)
  //         {
  //           base = func(base);
  //           if (base >= 10000)
  //             break;
  //           val.insert(base);
  //         }
  //       }
  //     });

  std::uint64_t sum = 0;
  for (int i = 0; i < 10000; ++i)
  {
    if (visited[i])
      sum += i;
  }
  // for (auto &e : visited)
  // {
  //   sum += e;
  // }
  // printSet(val);
  std::cout << "sum: " << sum << '\n';
  return 0;
}

/*
 * [A]
 * */
std::function<int(int)> append(int A)
{
  return [A](int a) { return 10 * a + A; };
}

/*
 * [*A]
 * */
std::function<int(int)> multi(int A)
{
  return [A](int a) { return a * A; };
}
/*
 * [/A]
 * */
std::function<int(int)> divide(int A)
{
  return [A](int a)
  {
    if (a == 0)
      return 0;
    return scast<int>(a / A);
  };
}
/*
 * [A->B]
 */
std::function<int(int)> replace(int A, int B)
{
  return [A, B](int base)
  {
    string str = std::to_string(base);
    string from = std::to_string(A);
    string to = std::to_string(B);
    size_t start = 0;
    while ((start = str.find(from, start)) != string::npos)
    {
      str.replace(start, from.length(), to);
      start += to.length();
    }
    return std::stoi(str);
  };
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

void printSet(const auto &set)
{
  for (const auto &elem : set)
    std::cout << elem << ' ';
  std::cout << '\n';
}
