#include <iostream>
#include <vector>
#include <algorithm>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n; std::cin >> n;
  std::vector<i64> pref(n+1,0);
  for (int i = 0; i < n; ++i) {
    i64 a; std::cin >> a;
    pref[i+1] = pref[i] + a;
  }
  const i64 inf = 4e18;
  std::vector<std::vector<i64>> dp(n, std::vector<i64>(n));
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <=n; l++) {
      int r = l + len - 1;
      dp[l][r] = inf;
      i64 sum = pref[r+1] - pref[l];
      for (int k = l; k < r; k++) 
          dp[l][r] = std::min(dp[l][r], dp[l][k] + dp[k+1][r] + sum);
    }
  }
  std::cout << dp[0][n-1] << '\n';
  return 0;
}
