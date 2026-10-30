#include <iostream>
#include <vector>
#include <windows.h>
#include <climits>

using namespace std;

struct Node {
    long long sum;
    int min;
    int max;
};

vector<Node> tree;
vector<int> A;

// Построение дерева отрезков
void build(int v, int tl, int tr) {
    if (tl == tr) {
        tree[v] = {A[tl], A[tl], A[tl]};
    }
    else {
        int tm = (tl + tr) / 2;

        build(v * 2, tl, tm);
        build(v * 2 + 1, tm + 1, tr);

        tree[v].sum = tree[v * 2].sum + tree[v * 2 + 1].sum;
        tree[v].min = std::min(tree[v * 2].min, tree[v * 2 + 1].min);
        tree[v].max = std::max(tree[v * 2].max, tree[v * 2 + 1].max);
    }
}

// Запрос суммы на отрезке
long long getSum(int v, int tl, int tr, int l, int r) {
    if (l > r)
        return 0;

    if (l == tl && r == tr)
        return tree[v].sum;

    int tm = (tl + tr) / 2;

    return getSum(v * 2, tl, tm, l, min(r, tm)) +
           getSum(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r);
}

// Запрос минимума на отрезке
int getMin(int v, int tl, int tr, int l, int r) {
    if (l > r)
        return INT_MAX;

    if (l == tl && r == tr)
        return tree[v].min;

    int tm = (tl + tr) / 2;

    return std::min(
        getMin(v * 2, tl, tm, l, min(r, tm)),
        getMin(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r)
    );
}

// Запрос максимума на отрезке
int getMax(int v, int tl, int tr, int l, int r) {
    if (l > r)
        return INT_MIN;

    if (l == tl && r == tr)
        return tree[v].max;

    int tm = (tl + tr) / 2;

    return std::max(
        getMax(v * 2, tl, tm, l, min(r, tm)),
        getMax(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r)
    );
}

// Обновление элемента массива
void update(int v, int tl, int tr, int pos, int newValue) {
    if (tl == tr) {
        tree[v] = {newValue, newValue, newValue};
        A[pos] = newValue;
    }
    else {
        int tm = (tl + tr) / 2;

        if (pos <= tm)
            update(v * 2, tl, tm, pos, newValue);
        else
            update(v * 2 + 1, tm + 1, tr, pos, newValue);

        tree[v].sum = tree[v * 2].sum + tree[v * 2 + 1].sum;
        tree[v].min = std::min(tree[v * 2].min, tree[v * 2 + 1].min);
        tree[v].max = std::max(tree[v * 2].max, tree[v * 2 + 1].max);
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int n;

    cout << "Введите количество элементов: ";
    cin >> n;

    if (n <= 0) {
        cout << "Размер массива должен быть больше нуля.\n";
        return 0;
    }

    A.resize(n);
    tree.resize(4 * n);

    cout << "Введите элементы массива:\n";

    for (int i = 0; i < n; i++)
        cin >> A[i];

    build(1, 0, n - 1);

    int choice;

    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Вывести массив\n";
        cout << "2. Найти сумму на отрезке\n";
        cout << "3. Найти минимум на отрезке\n";
        cout << "4. Найти максимум на отрезке\n";
        cout << "5. Изменить элемент массива\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        cin >> choice;

        int l, r, pos, value;

        switch (choice) {
        case 1:
            cout << "Массив: ";

            for (int x : A)
                cout << x << " ";

            cout << "\n";
            break;

        case 2:
            cout << "Введите границы l и r: ";
            cin >> l >> r;

            if (l < 0 || r >= n || l > r) {
                cout << "Некорректные границы отрезка.\n";
                break;
            }

            cout << "Сумма: " << getSum(1, 0, n - 1, l, r) << "\n";
            break;

        case 3:
            cout << "Введите границы l и r: ";
            cin >> l >> r;

            if (l < 0 || r >= n || l > r) {
                cout << "Некорректные границы отрезка.\n";
                break;
            }

            cout << "Минимум: " << getMin(1, 0, n - 1, l, r) << "\n";
            break;

        case 4:
            cout << "Введите границы l и r: ";
            cin >> l >> r;

            if (l < 0 || r >= n || l > r) {
                cout << "Некорректные границы отрезка.\n";
                break;
            }

            cout << "Максимум: " << getMax(1, 0, n - 1, l, r) << "\n";
            break;

        case 5:
            cout << "Введите индекс элемента и новое значение: ";
            cin >> pos >> value;

            if (pos < 0 || pos >= n) {
                cout << "Некорректный индекс.\n";
                break;
            }

            update(1, 0, n - 1, pos, value);

            cout << "Элемент успешно изменен.\n";
            break;

        case 0:
            cout << "Завершение программы.\n";
            break;

        default:
            cout << "Нет такого пункта меню.\n";
        }

    } while (choice != 0);

    return 0;
}
