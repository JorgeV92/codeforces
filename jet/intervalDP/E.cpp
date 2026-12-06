#include <iostream>
#include <vector>
#include <algorithm>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  i64 l; int n; std::cin >> l >> n;
  std::vector<i64> c(n+2);
  c[0] = 0; c[n+1] = l;
  for (int i = 1; i <= n; i++) std::cin >> c[i];
  int m = n+2;
  const i64 inf = 4e18;
  std::vector<std::vector<i64>> dp(m, std::vector<i64>(m));
  for (int len = 2; len < m; len++) {
    for (int i = 0; i + len < m; i++) {
      int j = i + len;
      dp[i][j] = inf;
      for (int k = i+1; k < j; k++) 
          dp[i][j] = std::min(dp[i][j], dp[i][k] + dp[k][j] + (c[j] - c[i]));
    }
  }
  std::cout << dp[0][n+1] << '\n';
  return 0;
}
