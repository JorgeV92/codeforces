#include <iostream>
#include <vector>
using i64 = long long;
const i64 inf = 4e18;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n; std::cin >> n; 
  std::vector<i64> d(n+1);
  for (int i = 0; i <= n; ++i) std::cin >> d[i];
  std::vector<std::vector<i64>> dp(n, std::vector<i64>(n));
  std::vector<std::vector<int>> split(n, std::vector<int>(n,-1));
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <= n; l++) {
      int r = l + len -1;
      dp[l][r] = inf;
      for (int k = l; k < r; k++) {
        i64 c = dp[l][k] + dp[k+1][r] + d[l] * d[k+1] * d[r+1];
        if (c < dp[l][r]) {
          dp[l][r] = c;
          split[l][r] = k;
        }
      }
    }
  }
  std::cout << dp[0][n-1] << '\n';
  auto print = [&](auto&& self, int l, int r) -> void {
    if (l == r) {
      std::cout << 'A' << l+1;
      return;
    }
    std::cout << '(';
    self(self, l, split[l][r]);
    std::cout << '*';
    self(self, split[l][r]+1, r);
    std::cout << ')';
  };
  print(print, 0, n-1);
  std::cout << '\n';
  return 0;
}
