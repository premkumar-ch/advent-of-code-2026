#include <bits/stdc++.h>
#define ll long long 
using namespace std;
void solve_puzzle1(int n,int m){
	vector<vector<char>> grid(n+1,vector<char>(m+1));
	for(int i=1;i<=n;++i){
		for(int j=1;j<=m;++j){
			cin>>grid[i][j];
		}
	}
	ll ans =0;
	for(int i=1;i<=n;++i){
		for(int j=1;j<=m;++j){
			if(grid[i][j] != '#') continue;
			int k = j+1;
			while(k<=m){
				if(grid[i][k]=='#'){
					int len=k-j;
					if(i+len <= n){
						if(grid[i+len][j]=='#' and grid[i+len][j+len]=='#'){
							ans++;
						}
					}
				}
				k++;
			}
		}
	}
	cout<<ans<<'\n';
}
void solve_puzzle2(int n, int m) {
	vector<vector<char>> grid(n + 1, vector<char>(m + 1));
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			cin >> grid[i][j];
		}
	}

	vector<pair<int, int>> hashes;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			if (grid[i][j] == '#') {
				hashes.push_back({i, j});
			}
		}
	}

	auto in_bounds = [&](int r, int c) {
		return r >= 1 && r <= n && c >= 1 && c <= m;
	};

	ll ans = 0;
	int k = static_cast<int>(hashes.size());
	for (int a = 0; a < k; ++a) {
		int r1 = hashes[a].first;
		int c1 = hashes[a].second;
		for (int b = 0; b < k; ++b) {
			if (a == b) continue;
			int r2 = hashes[b].first;
			int c2 = hashes[b].second;

			int dr = r2 - r1;
			int dc = c2 - c1;

			// 90-degree rotation of (dr, dc) is (-dc, dr)
			int r3 = r2 - dc;
			int c3 = c2 + dr;
			int r4 = r1 - dc;
			int c4 = c1 + dr;

			if (in_bounds(r3, c3) && in_bounds(r4, c4) &&
					grid[r3][c3] == '#' && grid[r4][c4] == '#') {
				++ans;
			}
		}
	}

	ans /= 4;
	cout << ans << '\n';
}
int main(){
	int n=141;
	solve_puzzle2(n,n);
	return 0;
}
