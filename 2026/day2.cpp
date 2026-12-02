#include <bits/stdc++.h>

using namespace std;


void calcDist(string program) {
    map<char, int> loc = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    
    int ans = 0;
    int curLoc = 0;
    for (auto c: program) {
        if (curLoc < loc[c]) {
            ans += (loc[c] - curLoc);
        } else {
            ans += (loc.size() - curLoc - 1) + (loc[c] + 1);
        }
        curLoc = loc[c];
    }
    cout << ans << endl;
}

void rearrange(string &s) {
    map<char, int> loc = {{'r', 0}, {'o', 5}, {'y', 4}, {'g', 3}, {'b', 2}, {'v', 1}};
    
    sort(s.begin(), s.end(), [&loc](char a, char b){return loc[a] < loc[b];});
}

int main() {
    string program;
    cin >> program;
    
    calcDist(program);
    
    rearrange(program);
    calcDist(program);
}
