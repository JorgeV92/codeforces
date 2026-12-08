#include <iostream>
#include <vector>
#include <algorithm>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n, m; std::cin >> n >> m;
  std::vector<i64> pref(n+1, 0), wpref(n+1, 0);
  for (int i = 0; i < n; ++i) {
    i64 h; std::cin >> h;
    pref[i+1] = pref[i] + h;
    wpref[i+1] = wpref[i] + h * (i+1);
  }
  while (m--) {
    int x, y; std::cin >> x >> y;
    i64 total = pref[y] - pref[x-1];
    i64 target = pref[x-1] + (total + 1) / 2;
    int p = std::lower_bound(pref.begin()+x, pref.begin() + y + 1, target) - pref.begin();
    i64 lsum = pref[p] - pref[x-1];
    i64 rsum = pref[y] - pref[p];
    i64 lw = wpref[p] - wpref[x-1];
    i64 rw = wpref[y] - wpref[p];
    i64 cost = (p * lsum - lw) + (rw - p * rsum);
    std::cout << p << ' ' << cost << '\n';
  }
  return 0;
}
