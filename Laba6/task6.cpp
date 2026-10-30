#include <iostream>
#include <vector>
#include <string>
#include <clocale>

using namespace std;

vector<int> prefixFunction(string s) {
    vector<int> p(s.size(), 0);

    for (int i = 1; i < s.size(); i++) {
        int j = p[i - 1];

        while (j > 0 && s[i] != s[j]) {
            j = p[j - 1];
        }

        if (s[i] == s[j]) {
            j++;
        }

        p[i] = j;
    }

    return p;
}

int main() {
    setlocale(LC_ALL, "Russian");

    string T;

    cout << "Введите строку: ";
    getline(cin, T);

    int n = T.size();

    if (n == 0) {
        cout << "Строка пустая." << endl;
        return 0;
    }

    vector<int> p = prefixFunction(T);

    int k1 = 1;
    string S = T;

    for (int i = 1; i <= p[n - 1]; i++) {
        if (n % i == 0) {
            bool ok = true;

            for (int j = i; j < n; j++) {
                if (T[j] != T[j % i]) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                k1 = n / i;
                S = T.substr(0, i);
                break;
            }
        }
    }

    cout << "\nЗадача 1:" << endl;
    cout << "Строка S: " << S << endl;
    cout << "Количество повторений: " << k1 << endl;

    int maxK = 1;

    for (int L = 1; L < n; L++) {
        vector<bool> A(n - L);

        for (int i = 0; i < n - L; i++) {
            A[i] = (T[i] == T[i + L]);
        }

        int count = 0;

        for (int i = 0; i < A.size(); i++) {
            if (A[i]) {
                count++;
            }
            else {
                count = 0;
            }

            int k = 1 + count / L;

            if (k > maxK) {
                maxK = k;
            }
        }
    }

    cout << "\nЗадача 2:" << endl;
    cout << "Максимальное количество повторений: " << maxK << endl;

    return 0;
}