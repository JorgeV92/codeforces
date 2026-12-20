#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
    int T; std::scanf("%d", &T);
    while (T--) {
        int n; std::scanf("%d", &n);
        std::vector<std::vector<int>> p(n, std::vector<int>(n)), a(n);
        for (auto &row : p) {
            for (int &x : row) std::scanf("%d", &x);
        }
        int k = 1;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            int length = *std::max_element(p[i].begin(), p[i].end());
            a[i].assign(length, 1);
            if (i == 0) continue;

            int best = 0;
            for (int j = 1; j < i; j++) {
                if (p[i][j] > p[i][best]) best = j;
            }
            int d = p[i][best], next = 1;
            for (int j = 0; j < i; j++) {
                if (j != best && p[i][j] != std::min(d, p[best][j])) {
                    ok = false;
                    break;
                }
                if (p[i][j] == d && d < (int)a[j].size()) {
                    next = std::max(next, a[j][d] + 1);
                }
            }
            if (!ok) break;
            std::copy_n(a[best].begin(), d, a[i].begin());
            if (d < length) {
                a[i][d] = next;
                k = std::max(k, next);
            }
        }
        if (!ok) {
            std::puts("No");
            continue;
        }
        std::printf("Yes\n%d\n", k);
        for (const auto &row : a) {
            std::printf("%zu", row.size());
            for (int x : row) std::printf(" %d", x);
            std::putchar('\n');
        }
    }
    return 0;
}
