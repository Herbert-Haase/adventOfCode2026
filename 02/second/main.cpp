#include <algorithm>
#include <cassert>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

/* Starting at a red waypoint, what distance would the program cause the robot
 *  to travel?
 *  roygbv * inf
 *  roygbv has size 6
 *
 *    f(x,y) -> (x-y+SIZE) % SIZE
 *    012345
 *
 *    roygbv
 * 0 r612345
 * 1 o561234
 * 2 y456123
 * 3 g345612
 * 4 b234561
 * 5 v123456
 */

static std::unordered_map<char, int> table = {{'r', 6}, {'o', 1}, {'y', 2},
                                              {'g', 3}, {'b', 4}, {'v', 5}};
constexpr char STARTPOINT = 'r';
char currentPos = STARTPOINT;
// static bool isRedWaypoint(char c) { return c == STARTPOINT; }
std::size_t travelcost = 0;
int SIZE = strlen("roygbv");
std::size_t costFunc(char currentPos, char instr)
{
  int d = (table[instr] - table[currentPos] + SIZE) % SIZE;
  return d == 0 ? SIZE : d;
}
// function: peek next character and compare with instr; get(); return
// costfunction(currentpos, instr);
// std::size_t getCost(char currentPos, char instr) {}
auto cmp = [](const char a, const char b) { return table[a] > table[b]; };

// for printing out list: https://en.cppreference.com/cpp/container/list/sort
std::ostream &operator<<(std::ostream &ostr, const std::list<char> &sorted_input)
{
  for (auto i : sorted_input)
    ostr << ", " << i;
  return ostr;
}

int main(void)
{
  std::ifstream input("input.txt", std::ios::binary);
  std::list<char> sorted_input{};

  if (input.is_open())
  {
    for (char instr = input.get(); input; instr = input.get())
    {
      if (std::strchr("roygbv", instr) == nullptr)
        continue;
      sorted_input.push_back(instr);
    }
    input.close();
    sorted_input.sort(cmp);
  }
  else
  {
    std::cerr << "unable to open file";
    exit(1);
  }
  std::cout << "descending:" << sorted_input << '\n';
  for (char instr : sorted_input)
  {
    travelcost += costFunc(currentPos, instr);
    currentPos = instr;
  }
  std::cout << "travelcost: " << travelcost << '\n';
}
