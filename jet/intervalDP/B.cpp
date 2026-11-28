#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  std::string s; std::cin >> s;
  int n= s.size();
  std::vector<std::vector<int>> dp(n, std::vector<int>(n));
  for (int len = 1; len <= n; len++) {
    for (int l = 0; l + len-1 < n; l++) {
      int r = l + len -1;
      if (len == 1) dp[l][r] = 1;
      else if (s[l] == s[r]) {
        dp[l][r] = (len==2 ? 2 : dp[l+1][r-1] + 2);
      } else {
        dp[l][r] = std::max(dp[l+1][r], dp[l][r-1]);
      }
    }
  }
  std::string left, right;
  int  l = 0, r = n-1;
  while (l<=r) {
    if (l == r) {
      left += s[l]; break;
    }
    if (s[l] == s[r]) {
      left += s[l];
      right += s[r];
      l++; r--;
    } else if (dp[l+1][r] >= dp[l][r-1]) {
      l++;
    } else r--;
  }
  std::string ans = left + std::string(right.rbegin(), right.rend());
  std::cout << dp[0][n-1] << '\n';
  std::cout << ans << '\n';
  return 0;
}
