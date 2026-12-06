#include <iostream>
#include <vector>
#include <algorithm>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n, k; std::cin >> n >> k;
  std::vector<int> a(n); for (int& x : a) std::cin >> x;
  for (int i = 0; i < k; i++) {
    int x; std::cin >> x;
    std::cout << std::lower_bound(a.begin(), a.end(), x) - a.begin()+1 << '\n';
  }
  return 0;
}
