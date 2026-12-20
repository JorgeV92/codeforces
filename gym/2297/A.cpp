#include <iostream>
#include <vector>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int T; std::cin >> T;
  while (T--) {
    int n; i64 x; std::cin >> n >> x;
    i64 curmax = 0, pref = 0, sum = x;
    for (int i = 0; i < n; i++) {
      i64 a; std::cin >> a;
      curmax = std::max(curmax, a);
      pref += curmax;
      sum += std::max(curmax, x);
      i64 b = pref + std::max(curmax, x);
      std::cout << std::max(sum, b) << ' ';
    }
    std::cout << '\n';
  }
  return 0;
}
