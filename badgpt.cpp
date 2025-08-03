#include <fstream>
#include <vector>

#define MOD ((long long)(1e9) + 7)
#define M_SIZ 2

using namespace std;

/* Functia inmulteste matricile de 2 * 2 a si b
si returneaza rezultatul in res */
void matrix_mult(int a[M_SIZ][M_SIZ], int b[M_SIZ][M_SIZ],
				 int res[M_SIZ][M_SIZ]) {
	for (int i = 0; i < M_SIZ; i++) {
		for (int j = 0; j < M_SIZ; j++) {
			res[i][j] = 0;
			for (int k = 0; k < M_SIZ; k++) {
				res[i][j] = (res[i][j] + 1LL * a[i][k] * b[k][j] % MOD) % MOD;
			}
		}
	}
}

/* Functia ridica matricea base de 2 * 2 la puterea exp si o intoarce
in matricea res*/
void matrix_pow(int base[M_SIZ][M_SIZ], long long exp,
				int res[M_SIZ][M_SIZ]) {
	res[0][0] = res[1][1] = 1;
	res[0][1] = res[1][0] = 0;

	int temp[M_SIZ][M_SIZ];

	while (exp > 0) {
		if (exp % 2 == 1) {
			matrix_mult(res, base, temp);
			for (int i = 0; i < M_SIZ; i++)
				for (int j = 0; j < M_SIZ; j++)
					res[i][j] = temp[i][j];
		}
		matrix_mult(base, base, temp);
		for (int i = 0; i < M_SIZ; i++)
			for (int j = 0; j < M_SIZ; j++)
				base[i][j] = temp[i][j];
		exp /= 2;
	}
}
/* Functia calculeaza in timp logaritmic al l-lea termen din
sirul Fibonacci*/
long long fibo(long long l) {
	if (l == 1) {
		return 1;
	}
	if (l == 2) {
		return 2;
	}
	int mat[M_SIZ][M_SIZ] = {{1, 1}, {1, 0}};
	int res[M_SIZ][M_SIZ];
	matrix_pow(mat, l, res);
	return res[0][0] % MOD;
}

long long get_result() {
	long long l;
	char n;
	long long res = 1;

	ifstream cin("badgpt.in");

	while (cin >> n >> l) {
		if (n == 'u' || n == 'n') {
			res = res * fibo(l) % MOD;
		}
	}
	cin.close();
	return res;
}

void print_result() {
	ofstream cout("badgpt.out");

	cout << get_result() % MOD << "\n";
	cout.close();
}

int main() {
	print_result();
}
