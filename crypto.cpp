#include <fstream>
#include <string>
#include <cmath>

#define MOD ((long long)1e9 + 7)

using namespace std;

long long dp[11][2];
int fv[26];

void move_row(int n) {
	for (int i = 0; i < n; i++) {
		dp[i][0] = dp[i][1] % MOD;
	}
}

int count_different(char s[], int l) {
	int cnt = 0;

	for (int i = 0; i < l; i++) {
		fv[s[i] - 'a']++;
	}
	for (int i = 0; i < 26; i++) {
		if (fv[i] > 0) {
			cnt++;
		}
	}
	return cnt;
}

long long get_result(string k, char s[], int n, int l) {
	int cnt_diff = count_different(s, l);
	long long pow_acc = 1;

	for (int i = n - 1; i >= 0; i--) {
		if (k[i] == '?') {
			dp[l - 1][1] = pow_acc + cnt_diff * dp[l - 1][0];
			pow_acc *= cnt_diff;
			pow_acc %= MOD;
		} else if (k[i] == s[l - 1]) {
			dp[l - 1][1] = pow_acc + dp[l - 1][0];
		} else {
			dp[l - 1][1] = dp[l - 1][0];
		}
		for (int j = l - 2; j >= 0; j--) {
			if (k[i] == '?') {
				dp[j][1] = cnt_diff * dp[j][0] + dp[j + 1][0];
			} else if (k[i] == s[j]) {
				dp[j][1] = dp[j][0] + dp[j + 1][0];
			} else {
				dp[j][1] = dp[j][0];
			}
		}
		move_row(l);
	}
	return dp[0][0];
}

void read_data(int& n, int& l, string& k, char s[11]) {
	ifstream cin("crypto.in");

	cin >> n >> l;
	cin >> k;
	cin >> s;
	cin.close();
}

void print_result(long long result) {
	ofstream cout("crypto.out");

	cout << result << '\n';
	cout.close();
}

int main() {
	char s[11];
	string k;
	int n, l;

	read_data(n, l, k, s);
	print_result(get_result(k, s, n, l));
}
