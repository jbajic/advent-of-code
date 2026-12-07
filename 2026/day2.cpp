#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <ranges>
#include <vector>

std::string get_input() {
  std::ifstream infile("input.txt");
  std::string line;
  std::getline(infile, line);

  return line;
}

size_t first(const auto &way, const auto &waypoints) {
  size_t distance{0};
  size_t current_position{0};
  for (size_t i{0}; i < way.size(); ++i) {
    auto const it_dist = waypoints.find(way[i]);

    if (it_dist > current_position) {
      distance += it_dist - current_position;
      current_position = it_dist;
    } else {
      distance += (waypoints.size() - current_position) + it_dist;
      current_position = it_dist;
    }
  }

  return distance;
}

// ryb
size_t second(const auto &way, const auto &waypoints) {
  std::map<char, int> way_map;
  for (const auto &w : way) {
    if (way_map.contains(w)) {
      way_map[w] += 1;
    } else {
      way_map[w] = 1;
    }
  }

  // rby
  std::string new_way = waypoints;
  std::ranges::reverse(new_way.begin()+1, new_way.end());

  std::string new_way_2;
  for(const auto elem: new_way) {
    if(way_map.contains(elem)) {
      new_way_2.append(way_map[elem], elem);
    }
  }
  std::cout << "Rearranged: " << new_way_2 << std::endl;

  return first(new_way_2, waypoints);
}

int main() {
  const std::string waypoints = "roygbv";
  const auto way = get_input();
  std::cout << "way: " << way << std::endl;

  auto const res1 = first(way, waypoints);
  auto const res2 = second(way, waypoints);

  std::cout << "Total distance is for 1 " << res1 << std::endl;
  std::cout << "Total distance is for 2 " << res2 << std::endl;

  return 0;
}
