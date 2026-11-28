#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  std::string s; std::cin >> s;
  int n = s.size();
  std::vector<std::vector<int>> dp(n, std::vector<int>(n));
  std::vector<std::vector<int>> opt(n, std::vector<int>(n,-1));
  auto match = [](char a, char b) {
    return ((a == '(' && b == ')') || (a == '[' && b == ']'));
  };
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <= n; l++) {
      int r = l + len - 1;
      dp[l][r] = dp[l+1][r];
      for (int k = l+1; k <= r; k++) {
        if (!match(s[l], s[k])) continue;
        int in = (l+1 < k ? dp[l+1][k-1] : 0);
        int out = (k < r ? dp[k+1][r] : 0);
        int v = 2 + in + out;
        if (v > dp[l][r]) {
          dp[l][r] = v; opt[l][r] = k;
        }
      }
    }
  }
  std::string ans{};
  auto build = [&](auto&& self, int l , int r) -> void {
    if (l >= r) return;
    int k = opt[l][r];
    if (k == -1) {
      self(self, l+1, r);
      return;
    }
    ans += s[l];
    self(self, l+1, k-1);
    ans += s[k];
    self(self, k+1, r);
  };
  build(build, 0, n-1);
  std::cout << dp[0][n-1] << '\n';
  std::cout << ans << '\n';
  return 0;
}
