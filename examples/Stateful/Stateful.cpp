#include <cstdint>
#include <print>
#include <vector>

#include "m4th-tk.h"

int main() {
  std::vector<int64_t> SampleArray = {0, 1, 2, 3, 4, 5, 6};

  // Prefix Sums
  auto ThePrefixSum = m4th::PrefixSum<int64_t>(SampleArray);
  std::print("Query Prefix: {}", ThePrefixSum.queryPrefix(3));
  std::print("Query Range: {}", ThePrefixSum.queryRange(0, 1));

  // Fenwick Trees
  auto TheFenwickTree = m4th::FenwickTree<int64_t>(SampleArray);
  TheFenwickTree.pointUpdate(1, 13);
  std::print("Fenwick Query", ThePrefixSum.queryPrefix(1));

  // Segment Trees

  return 0;
}
