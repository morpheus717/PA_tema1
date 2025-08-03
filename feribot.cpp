#include <fstream>
#include <vector>
#include <climits>

using namespace std;

void read_data(vector<long long>& v, int& n, int& k) {
	ifstream fin("feribot.in");

	fin >> n >> k;
	for (int i = 0; i < n; i++) {
		long long x;
		fin >> x;
		v.push_back(x);
	}

	fin.close();
}

void print_data(long long result) {
	ofstream fout("feribot.out");

	fout << result << '\n';
	fout.close();
}

/* verifica daca masinile pot trece intr-un singur drum
cu costul maxim capacity */
bool check(vector<long long>& v, int n, long long capacity, int k) {
	long long copy = capacity;
	for (int i = 0; i < n ; i++) {
		if (copy >= v[i]) {
			copy -= v[i];
		} else {
			k--;
			copy = capacity - v[i];
		}
		if (k <= 0) {
			return false;
		}
	}
	return true;
}

long long get_result(vector<long long>& v, int n, int k) {
	// left e maximul din vector, iar right e suma elementelor din el
	long long left = LONG_LONG_MIN, right = 0;
	long long result = LONG_LONG_MAX;
	for (long long& it : v) {
		if (left < it) {
			left = it;
		}
		right += it;
	}
	while (left <= right) {
		long long mid = (left + right) / 2;
		if (check(v, n, mid, k)) {
			result = mid;
			right = mid - 1;
		} else {
			left = mid + 1;
		}
	}
	return result;
}

int main() {
	int n, k;
	vector<long long> v;

	read_data(v, n, k);

	print_data(get_result(v, n, k));

	return 0;
}
