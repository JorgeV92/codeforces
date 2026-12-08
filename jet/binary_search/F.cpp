#include <iostream>
#include <vector>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n, k; std::cin >> n >> k;
  std::vector<int> A(n); for (int& x : A) std::cin >> x;

  auto bs_lower = [&](const auto& B, int x) -> int {
    int l = 0, r = B.size();
    while (l < r) {
      int m  = l + (r-l) / 2;
      if (B[m] <= x) l = m + 1;
      else r = m; 
    }
    return l;
  };

  while (k--) {
    int x; std::cin >> x;
    std::cout << bs_lower(A, x) << '\n';
  }

  return 0;
}
