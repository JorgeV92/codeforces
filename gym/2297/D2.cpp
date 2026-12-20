#include <iostream>
#include <numeric>
#include <vector>
using i64 = long long;
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int T; std::cin >> T;
    while (T--) {
        int n, m; std::cin >> n >> m;
        std::vector<int> a(n);
        i64 sum = 0;
        for (int &x : a) {
            std::cin >> x;
            sum += x;
        }
        if (n == 1) {
            std::cout << sum << "\n0\n";
            continue;
        }
        int g = std::gcd(n - 1, m);
        i64 limit = 1LL * n * (m - 1);
        i64 loss = (limit - sum) % g;
        i64 ans = limit - loss;

        i64 gain = ans - sum;
        while (gain % (n - 1) != 0) gain += m;
        i64 shift = gain / (n - 1);
        std::cout << ans << '\n';
        for (int i = 0; i < n; i++) {
            i64 target = m - 1;
            if (i == n - 1) target -= loss;
            i64 count = (a[i] + shift - target + m) % m;
            std::cout << (i ? " " : "") << count;
        }
        std::cout << '\n';
    }
    return 0;
}
