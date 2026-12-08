#include <iostream>
#include <vector>
#include <algorithm>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n; std::cin >> n;
  std::vector<int> a(n); for (int& x : a) std::cin >> x;
  std::sort(a.begin(), a.end());
  int k; std::cin >> k;
  while (k--) {
    int l, r; std::cin >> l >> r;
    int i = std::lower_bound(a.begin(), a.end(), l) - a.begin();
    int j = std::upper_bound(a.begin(), a.end(), r) - a.begin();
    std::cout << j - i << ' ';
  }
  std::cout << '\n';
  return 0;
}
