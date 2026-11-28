#include <iostream>
#include <vector>
#include <string>
const int mod = 1000000007;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  std::string s; std::cin >> s;
  int n = s.size();
  std::vector<std::vector<int>> dp(n,std::vector<int>(n));
  for (int i = 0; i < n; i++) dp[i][i] = 1;
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <= n; l++) {
      int r = l + len -1;
      if (s[l] == s[r]) dp[l][r] = (dp[l+1][r] + dp[l][r-1] + 1) % mod;
      else {
        dp[l][r] = (dp[l+1][r] + dp[l][r-1] - dp[l+1][r-1]) % mod;
        if (dp[l][r] < 0) dp[l][r] += mod;
      }
    } 
  }
  std::cout << dp[0][n-1] << '\n';
  return 0;
}
