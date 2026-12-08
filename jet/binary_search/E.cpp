#include <iostream>
#include <vector>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n, k; std::cin >> n >> k;
  std::vector<int> A(n); for (int& x  : A) std::cin >> x;

  auto binary_search_lower = [&](const auto& B, int x) -> bool {
    int l = 0, r = B.size() - 1;
    while (l < r) {
      int m = l + (r-l) / 2;
      if (B[m] < x) l = m + 1;
      else r = m;
    }
    return B[l] == x;
  };

  while (k--) {
    int x; std::cin >> x;
    if (binary_search_lower(A, x)) std::cout << "YES\n";
    else std::cout << "NO\n";
  }
  return 0;
}
