#include <bits/stdc++.h>

using namespace std;

void solve(unordered_map<int, int> count, bool useSmallest) {
    if (useSmallest) {
        for (auto &i: count) {
            i.second = - i.second;
        }
    }
    
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    for (auto i: count) {
        if (pq.size() < 3 || pq.top().first < i.second) {
            pq.push({i.second, i.first});
        }
        if (pq.size() > 3) {
            pq.pop();
        }
    }
    
    long long ans = 1;
    while (pq.size()) {
        ans *= pq.top().second;
        pq.pop();
    }
    
    cout << ans << endl;
}

int main() {
    unordered_map<int, int> count;
    int tmp;
    while (cin >> tmp) {
        count[tmp]++;
    }
    
    solve(count, false);
    solve(count, true);
}
