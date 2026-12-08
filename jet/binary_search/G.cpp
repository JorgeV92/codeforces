#include <iostream>
#include <vector>
#include <algorithm>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int N; std::cin >> N;
  std::vector<i64> A(N), B(N);
  for (auto& x : A) std::cin >> x;
  for (auto& x : B) std::cin >> x;
  std::vector<i64> pref(N+1);
  for (int i = 0; i < N; i++) pref[i+1] = pref[i] + A[i];
  for (int i = 0; i < N; i++) {
    i64 t = pref[i] + B[i];
    int j = std::lower_bound(pref.begin(), pref.end(), t) - pref.begin();
    std::cout << std::min(j, N) << ' ';
  }
  std::cout << '\n';
  return 0;
}
