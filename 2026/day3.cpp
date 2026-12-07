#include <bits/stdc++.h>

using namespace std;

void solve(vector < string > & grid) {
    int ans = 0, n = grid.size();
    for (int i = 0; i < n; i++) {
        vector < int > treesInRow;
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '#') {
                for (auto k: treesInRow) {
                    int d = j - k;
                    if (i - d >= 0 && grid[i - d][j] == '#' && j - d >= 0 && grid[i - d][j - d] == '#') {
                        ans++;
                    }
                }
                treesInRow.push_back(j);
            }
        }
    }

    cout << ans << endl;
}

void solve2(vector < string > & grid) {
    int ans = 0, n = grid.size();
    vector < vector < int >> treesByRow(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '#') {
                for (int k = 0; k <= i; k++) {
                    for (auto l: treesByRow[k]) {
                        if (l >= j) {break;}
                        int d1 = i - k, d2 = j - l;
                        int p1_x = i - d1 - d2, p1_y = j - d2 + d1;
                        int p2_x = i - d2, p2_y = j + d1;
                        if (p1_x > -1 && p1_x < n && p1_y > -1 && p1_y < n &&
                            grid[p1_x][p1_y] == '#' &&
                            p2_x > -1 && p2_x < n && p2_y > -1 && p2_y < n &&
                            grid[p2_x][p2_y] == '#')
                        {
                            ans++;
                        }

                    }
                }
                treesByRow[i].push_back(j);
            }
        }
    }

    cout << ans << endl;
}

int main() {
    string cur;
    std::vector < string > grid;
    while (cin >> cur) {
        grid.push_back(cur);
    }

    solve(grid);
    solve2(grid);
}
