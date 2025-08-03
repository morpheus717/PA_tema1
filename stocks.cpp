#include <fstream>
#include <vector>
#include <tuple>
#include <climits>

using namespace std;

int dp[101][501][101];

void read_data(int& n, int& b, int& l,
			   vector<tuple<int, int, int>>& val_loss_win) {
	ifstream fin("stocks.in");

	fin >> n >> b >> l;
	val_loss_win.resize(n + 1);

	for (int i = 1; i <= n; i++) {
		int curr_val, min_val, max_val;

		fin >> curr_val >> min_val >> max_val;
		val_loss_win[i] = (make_tuple(curr_val, curr_val - min_val,
										max_val - curr_val));
	}
	fin.close();
}

int get_result(int n, int b, int l,
			   vector<tuple<int, int, int>>& val_loss_win) {
	/* dp[i][j][k] = max(dp[i - 1][j][k],
	dp[i - 1][j - loss_current][k - cost_current] + win_current)*/
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= b; j++) {
			for (int k = 1; k <= l; k++) {
				dp[i][j][k] = dp[i - 1][j][k];
				if ((j - get<0>(val_loss_win[i]) >= 0)
					&& (k - get<1>(val_loss_win[i]) >= 0)) {
						dp[i][j][k] = max(dp[i - 1][j][k],
						dp[i - 1][j - get<0>(val_loss_win[i])]
						[k - get<1>(val_loss_win[i])]
						+ get<2>(val_loss_win[i]));
					}
			}
		}
	}
	return dp[n][b][l];
}

void print_data(int result) {
	ofstream fout("stocks.out");

	fout << result << "\n";
	fout.close();
}

int main() {
	int n, b, l;
	vector<tuple<int, int, int>> val_loss_win;

	read_data(n, b, l, val_loss_win);

	print_data(get_result(n, b, l, val_loss_win));
}
