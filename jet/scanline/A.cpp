#include <iostream>
#include <vector>
#include <algorithm>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n, m; std::cin >> n >> m;
  std::vector<int> L(n), R(n);
  for (int i = 0; i < n; ++i) {
    int a, b; std::cin >> a >> b;
    if (a > b) std::swap(a, b);
    L[i] = a; R[i] = b;
  }
  std::sort(L.begin(), L.end());
  std::sort(R.begin(), R.end());
  for (int i = 0; i < m; i++) {
    int x; std::cin >> x;
    int ss = std::upper_bound(L.begin(), L.end(), x) - L.begin();
    int ee = std::lower_bound(R.begin(), R.end(), x) - R.begin();
    std::cout << ss - ee << ' ';
  }
  std::cout << '\n';
  return 0;
}
