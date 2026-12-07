#include <bits/stdc++.h>

using namespace std;

struct operation {
    string opType;
    int n, m;
    operation(string op) {
        opType = op;
    }
    operation(string op, int a) {
        opType = op;
        n = a;
    }
    operation(string op, int a, int b) {
        opType = op;
        n = a;
        m = b;
    }
};

int oct(int n) {
    int ans = 0, mul = 1;
    while (n) {
        ans += n % 8 * mul;
        mul *= 10;
        n /= 8;
    }
    return ans;
}

int append(int a, int b) {
    int mul = 1;
    for (int tmp = b; tmp > 0; tmp /= 10) {
        mul *= 10;
    }
    return a * mul + b;
}

string replace(string s, string pat, string replacement) {
    int start = 0, pos = -1;
    while (start < s.size() && (pos = s.find(pat, start)) != std::string::npos) {
        s.replace(pos, pat.size(), replacement);
        start = pos + pat.size();
    }
    return s;
}

int apply(int cur, operation * op) {
    if (op -> opType == "oct") {
        return oct(cur);
    } else if (op -> opType == "bksp") {
        return cur / 10;
    } else if (op -> opType == "append") {
        return append(cur, op -> n);
    } else if (op -> opType == "*") {
        return cur * op -> n;
    } else if (op -> opType == "/") {
        return cur / op -> n;
    } else if (op -> opType == "->") {
        return stoi(replace(to_string(cur), to_string(op -> n), to_string(op -> m)));
    }
    return 0;
}

void solve(vector < operation * > & ops) {
    unordered_set < int > nums;
    nums.insert(0);
    int applied = 0;
    while (applied < 3) {
        unordered_set < int > newNums;
        for (auto i: nums) {
            for (auto op: ops) {
                newNums.insert(apply(i, op));
            }
        }
        nums = newNums;
        applied++;
    }

    int ans = 0;
    for (auto n: nums) {
        ans += n;
    }
    cout << ans << endl;
}

void solve2(vector < operation * > & ops) {
    unordered_set < int > nums;
    unordered_set < int > final;
    nums.insert(0);
    while (true) {
        unordered_set < int > newNums;
        for (auto i: nums) {
            for (auto op: ops) {
                int transformed = apply(i, op);
                if (transformed <= 9999 && final.find(transformed) == final.end()) {
                    newNums.insert(transformed);
                    final.insert(transformed);
                }
            }
        }
        if (!newNums.size()) {
            break;
        }
        nums = newNums;
    }

    int ans = 0;
    for (auto n: final) {
        ans += n;
    }
    cout << ans << endl;
}

int main() {
    vector < operation * > ops;
    string but;
    while (cin >> but) {
        if (but == "[oct]") {
            ops.push_back(new operation("oct"));
        } else if (but == "[bksp]") {
            ops.push_back(new operation("bksp"));
        } else if (but[1] == '*') {
            // cout << but.substr(2, but.size() - 3) << endl;
            ops.push_back(new operation("*", stoi(but.substr(2, but.size() - 3))));
            // cout << ops.back()->opType << " " << ops.back()->n << endl;
        } else if (but[1] == '/') {
            ops.push_back(new operation("/", stoi(but.substr(2, but.size() - 3))));
        } else if (but.find('-') != std::string::npos) {
            int a[2] = {
                0,
                0
            }, i = 1, in = 0;
            while (i < but.size() - 1) {
                if (but[i] == '-') {
                    i += 2;
                    in ++;
                } else {
                    a[in] = a[in] * 10 + (but[i++] - '0');
                }
            }
            ops.push_back(new operation("->", a[0], a[1]));
        } else {
            ops.push_back(new operation("append", stoi(but.substr(1, but.size() - 2))));
        }
    }
    solve(ops);
    solve2(ops);
}
