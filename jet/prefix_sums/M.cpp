#include <iostream>
#include <vector>
#include <cstdlib>
using i64 = long long;
int main() {
  std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
  int H, W, D; std::cin>>H>>W>>D;
  int N = H*W;
  std::vector<int> row(N+1), col(N+1);
  for (int i=1;i<=H;i++) {
    for (int j=1;j<=W;j++) {
      int x; std::cin>>x;
      row[x]=i;
      col[x]=j;
    }
  }
  std::vector<i64> pref(N+1);
  for (int x=D+1;x<=N;x++) {
    int y=x-D;
    i64 dist = std::abs(row[y]-row[x]) + std::abs(col[y]-col[x]);
    pref[x]=pref[y]+dist;
  }
  int q; std::cin>>q;
  while (q--) {
    int L, R; std::cin>>L>>R;
    std::cout << pref[R]-pref[L] << '\n';
  }
  
  return 0;
}
