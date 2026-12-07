#include <bits/stdc++.h>

using namespace std;

int solve(string & s) {
    vector < pair < string, int >> shorterStrings; // {string: current index}
    for (int i = 0; i < s.size(); i++) {
        for (auto it = shorterStrings.begin(); it != shorterStrings.end();) {
            if (( * it).first[( * it).second] != s[i] && ( * it).first[( * it).second] != '?' && s[i] != '?')
            {
                it = shorterStrings.erase(it);
            }
            else
            {
                if (( * it).first[( * it).second] == '?' && s[i] != '?') {
                    ( * it).first[( * it).second] = s[i];
                }
                ( * it).second = (( * it).second + 1) % ( * it).first.size();
                it++;
            }
        }
        shorterStrings.push_back({
            s.substr(0, i + 1),
            0
        });
    }

    return shorterStrings[0].first.size();
}

int main() {
    string s = "", cur;
    int ans = 0;
    while (cin >> cur) {
        ans += solve(cur);
        s += cur;
    }
    cout << ans << endl;
    cout << solve(s) << endl;
}
