#include <bits/stdc++.h>
using namespace std;
void solve_puzzle1(int n) {
    vector<string> in(n);

	for (auto &x : in) {
		cin >> x;
		x = x.substr(1, x.size() - 2);
	}

    set<long long> numbers = {0};

    for (int i = 0; i < 3; ++i) {
        set<long long> tmp;

        for (auto num : numbers) {
            for (auto but : in) {
                long long res = num;

                if (but[0] == '*' ) {
                    res = num * stoll(but.substr(1));
                }
                else if (but[0] == '/') {
                    res = num / stoll(but.substr(1));
                }
                else if (but == "oct") {
                    if (num == 0) {
                        res = 0;
                    } else {
                        string s = "";
                        long long x = num;

                        while (x > 0) {
                            s += char('0' + x % 8);
                            x /= 8;
                        }

                        reverse(s.begin(), s.end());
                        res = stoll(s);
                    }
                }
                else if (but == "bksp") {
                    res = num / 10;
                }
                else if (but.find("->") != string::npos) {
                    int a = but[0] - '0';
                    int b = but[but.size() - 1] - '0';

                    string s = to_string(num);

                    for (char &c : s) {
                        if (c - '0' == a)
                            c = char('0' + b);
                    }

                    res = stoll(s);
                }
                else {
                    // Append a digit
                    res = num * 10 + stoll(but);
                }

                tmp.insert(res);
            }
        }

        numbers.insert(tmp.begin(), tmp.end());
    }

    long long ans = 0;
    for (auto x : numbers) ans += x;

    cout << ans << '\n';
}
void solve_puzzle2(int n) {
    vector<string> in(n);

    for (auto &x : in) {
        cin >> x;
        x = x.substr(1, x.size() - 2);
    }

    set<int> visited = {0};
    queue<int> q;

    q.push(0);

    while (!q.empty()) {
        int num = q.front();
        q.pop();

        for (auto but : in) {
            int res = num;

            if (but[0] == '*') {
                res = num * stoi(but.substr(1));
            }
            else if (but[0] == '/') {
                res = num / stoi(but.substr(1));
            }
            else if (but == "oct") {
                string s = "";
                int x = num;

                if (x == 0) s = "0";

                while (x > 0) {
                    s += char('0' + x % 8);
                    x /= 8;
                }

                reverse(s.begin(), s.end());
                res = stoi(s);
            }
            else if (but == "bksp") {
                res = num / 10;
            }
            else if (but.find("->") != string::npos) {
                int a = but[0] - '0';
                int b = but.back() - '0';

                string s = to_string(num);

                for (char &c : s) {
                    if (c == char('0' + a))
                        c = char('0' + b);
                }

                res = stoi(s);
            }
            else {
                // Append digit
                res = num * 10 + stoi(but);
            }

            // Ignore operations that exceed 4 digits
            if (res > 9999) continue;

            // Only visit new numbers
            if (visited.insert(res).second) {
                q.push(res);
            }
        }
    }

    long long ans = 0;

    for (int x : visited)
        ans += x;

    cout << ans << '\n';
}
int main(){
	int n=9;
//	solve_puzzle1(n);
	solve_puzzle2(n);
	return 0;
}
