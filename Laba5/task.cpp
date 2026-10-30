#include <iostream>
#include <vector>
#include <stack>
#include <clocale>

using namespace std;

vector<vector<int>> graph;
vector<int> color;
stack<int> st;
bool isCycled = false;

void DFS(int s) {
    color[s] = 1;

    for (int i = 0; i < graph[s].size(); i++) {
        int to = graph[s][i];

        if (color[to] == 0) {
            DFS(to);
        }
        else if (color[to] == 1) {
            isCycled = true;
        }
    }

    color[s] = 2;
    st.push(s);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n, m;

    cout << "Введите количество вершин: ";
    cin >> n;

    cout << "Введите количество ребер: ";
    cin >> m;

    graph.resize(n);
    color.assign(n, 0);

    cout << "Введите ребра графа (откуда куда):" << endl;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        graph[a - 1].push_back(b - 1);
    }

    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            DFS(i);
        }
    }

    if (isCycled) {
        cout << "В графе обнаружен цикл. Топологическая сортировка невозможна." << endl;
    }
    else {
        cout << "Топологический порядок вершин: ";

        while (!st.empty()) {
            cout << st.top() + 1 << " ";
            st.pop();
        }

        cout << endl;
    }

    return 0;
}