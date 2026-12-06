#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using i64 = long long;
const i64 inf = 4e18;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int n; std::cin >> n; 
  std::vector<i64> a(n); for (int i = 0; i < n; ++i) std::cin >> a[i];
  std::string ops{};
  if (n>1) std::cin >> ops;
  std::vector<std::vector<i64>> mx(n, std::vector<i64>(n, -inf));
  std::vector<std::vector<i64>> mn(n, std::vector<i64>(n, inf));
  for (int i = 0; i < n; i++) mx[i][i] = mn[i][i] = a[i];
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <= n; l++) {
      int r = l + len - 1;
      for (int k = l; k < r; k++) {
        if (ops[k] == '+') {
          mx[l][r] = std::max(mx[l][r], mx[l][k] + mx[k+1][r]);
          mn[l][r] = std::min(mn[l][r], mn[l][k] + mn[k+1][r]);
        } else {
          i64 cands[4] = {
            mx[l][k] * mx[k+1][r],
            mx[l][k] * mn[k+1][r],
            mn[l][k] * mx[k+1][r],
            mn[l][k] * mn[k+1][r]
          };
          for (auto& v : cands) {
            mx[l][r] = std::max(mx[l][r], v);
            mn[l][r] = std::min(mn[l][r], v);
          }
        }
      }
    }
  }
  std::cout << mx[0][n-1] << '\n';
  return 0;
}
