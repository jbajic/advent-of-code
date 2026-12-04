#include <algorithm>
#include <iostream>
#include <array>
#include <ranges>
#include <fstream>
#include <vector>
#include <map>

std::vector<int> get_numbers() {
  std::vector<int> nums;

  std::ifstream file("input.txt");
  std::string str;
  std::string file_contents;
  while (std::getline(file, str)) {
    nums.push_back(std::stoi(str));
  }

  return nums;
}

struct Candidate {
  int id;
  int count;
};


std::vector<Candidate> most_common_candidates(const std::map<int, int>& elems) {
  std::vector<Candidate> candidates;
  candidates.reserve(3);
  for (const auto& [id, count]: elems) {
    if (candidates.size() < 3) {
      candidates.push_back({id, count});
    } else {
      candidates.push_back({id, count});
      std::ranges::sort(candidates, std::ranges::greater{}, &Candidate::count);
      candidates.pop_back();
    }
  }

  return candidates;
}

std::vector<Candidate> least_common_candidates(const std::map<int, int> elems) {
  std::vector<Candidate> candidates;
  candidates.reserve(3);
  for (const auto& [id, count]: elems) {
    if (candidates.size() < 3) {
      candidates.push_back({id, count});
    } else {
      candidates.push_back({id, count});
      std::ranges::sort(candidates, std::ranges::less{}, &Candidate::count);
      candidates.pop_back();
    }
  }

  return candidates;
}

int main() {
  const auto items = get_numbers();
  std::cout << items.size() << std::endl;

  std::map<int, int> elems;
  for(const auto& item: items) {
    if(elems.contains(item)) {
      elems[item] += 1;
    } else {
      elems[item] = 1;
    }
  }

  auto const mos_common = most_common_candidates(elems);
  const auto res1 = std::ranges::fold_left(mos_common | std::views::transform(&Candidate::id), 1, std::multiplies{});
  std::cout << "Res1: " << res1 << std::endl;

  auto const least_common = least_common_candidates(elems);
  const auto res2 = std::ranges::fold_left(least_common | std::views::transform(&Candidate::id), 1, std::multiplies{});
  std::cout << "Res2: " << res2 << std::endl;

  return 0;
}
