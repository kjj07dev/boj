#include <bits/stdc++.h>

using namespace std;

const int MAX = 1000000;
const int M = 500000;

int bits[M + 1];
bool alive[M + 1];

void Add(int idx, int val) {
    for (; idx <= M; idx += idx & -idx) {
        bits[idx] += val;
    }
}

int FindK(int k) {
    int idx = 0;
    for (int i = 1 << 18; i > 0; i >>= 1) {
        if (idx + i <= M && bits[idx + i] < k) {
            k -= bits[idx + i];
            idx += i;
        }
    }
    return idx + 1;
}

void precompute() {
    for (int i = 1; i <= M; ++i) {
        bits[i] = i & -i;
        alive[i] = true;
    }

    int remain = M;
    for (int s = 2; ; ++s) {
        if (s > remain) break;
        
        int k_idx = FindK(s);
        int k = 2 * k_idx - 1;
        if (k > remain) break;

        int m = remain / k;
        for (int i = m; i >= 1; --i) {
            int delIdx = FindK(i * k);
            alive[delIdx] = false;
            Add(delIdx, -1);
        }
        remain -= m;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);

    precompute();

    int T;
    if (cin >> T) {
        while (T--) {
            int n;
            cin >> n;
            if (n % 2 == 1 && alive[(n + 1) / 2]) {
                cout << "lucky\n";
            } else {
                cout << "unlucky\n";
            }
        }
    }
    return 0;
}
/*
    BIT와 이분탐색을 사용하여 만들었습니다.
    역순 삭제를 생각하는데 좀 걸렸네요.

    풀고 나서 생각해봤는데
    
    동적압축과 상수 커팅을 좀 했으면 한 8ms나오지 않았을까 싶습니다.

    대략 2/3의 연산이 없어지고 이분탐색 횟수 자체도 줄어드니 효율성 개선이 컸을것같네요.
    뭐 어찌됐던 나중의 제가 아래 따로 구현하지 않을까요?
*/