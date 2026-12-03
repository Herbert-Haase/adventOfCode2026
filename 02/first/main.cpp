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

constexpr char STARTPOINT = 'r';
char currentPos = STARTPOINT;
// static bool isRedWaypoint(char c) { return c == STARTPOINT; }
std::size_t travelcost = 0;
std::size_t SIZE = strlen("roygbv");
// costfunction f(x,y) -> (x-y+SIZE) % SIZE
std::size_t costFunc(char currentPos, char instr)
{
  std::unordered_map<char, int> table = {{'r', 6}, {'o', 1}, {'y', 2},
                                         {'g', 3}, {'b', 4}, {'v', 5}};
  int d = (table[instr] - table[currentPos] + (int)SIZE) % (int)SIZE;
  return d == 0 ? SIZE : d;
}
// function: peek next character and compare with instr; get(); return
// costfunction(currentpos, instr);
// std::size_t getCost(char currentPos, char instr) {}

int main(void)
{
  char instr;
  std::ifstream input("input.txt", std::ios::binary);
  if (input.is_open())
  {
    for (instr = input.get(); input; instr = input.get())
    {
      if (std::strchr("roygbv", instr) == nullptr)
        continue;
      travelcost += costFunc(currentPos, instr);
      currentPos = instr;
    }
    input.close();
    std::cout << "travelcost: " << travelcost << '\n';
  }
  else
  {
    std::cerr << "unable to open file";
  }
}
