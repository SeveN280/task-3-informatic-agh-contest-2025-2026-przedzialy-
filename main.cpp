#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
using namespace std;

vector<long long> lp;

void eratosthenes(long long n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for (long long i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    for (long long i = 2; i <= n; i++) {
        if (isPrime[i]) {
            lp.push_back(i);
        }
    }
}

bool hasRepeatingDigits(const string& s) {
    unordered_set<char> seen;
    for (char c : s) {
        if (seen.count(c)) {
            return true;
        }
        seen.insert(c);
    }
    return false;
}

bool isPrimeNum(long long num) {
    return binary_search(lp.begin(), lp.end(), num);
}

bool isPrimeNumManual(long long num) {
    if (num < 2) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (long long i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

bool checkPrime(long long num) {
    if (num <= 10000000) {
        return isPrimeNum(num);
    }
    else {
        return isPrimeNumManual(num);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string a;
    cin >> a;
    int n = a.size();

    eratosthenes(10000000);
    vector<int> dp(n + 1, -1);
    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = i - 1; j >= 0; j--) {
            if (dp[j] == -1) {
                continue;
            }
            if (j == 0 && i == n) {
                continue;
            }

            string segment = a.substr(j, i - j);


            size_t first_nonzero = segment.find_first_not_of('0');
            if (first_nonzero != string::npos) {
                segment = segment.substr(first_nonzero);
            } else {
                segment = "0";
            }


            if (hasRepeatingDigits(segment)) {
                continue;
            }

            long long num = stoll(segment);

            if (!checkPrime(num)) continue;

            if (dp[i] == -1 || dp[j] + 1 < dp[i])
            {
                dp[i] = dp[j] + 1;

            }
        }
    }

    if (dp[n] == -1 || dp[n] < 2) {
        cout << "BRAK";
    }
    else
    {
        cout << dp[n];

    }


    return 0;
}
