#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Стек с поиском минимума за O(1)
class MinStack
{
private:
    struct Pair
    {
        int first;
        int second;
    };

    vector<Pair> A;

public:
    // Добавление элемента
    void push(int value)
    {
        int currentMin = value;

        if (!A.empty())
        {
            currentMin = min(value, A.back().second);
        }

        A.push_back({value, currentMin});
    }

    // Извлечение элемента
    int pop()
    {
        if (A.empty())
        {
            throw runtime_error("Stack is empty");
        }

        int value = A.back().first;
        A.pop_back();

        return value;
    }

    // Получение минимума
    int getMin() const
    {
        if (A.empty())
        {
            throw runtime_error("Stack is empty");
        }

        return A.back().second;
    }

    // Проверка на пустоту
    bool empty() const
    {
        return A.empty();
    }
};

// Очередь с поиском минимума за O(1)
class MinQueue
{
private:
    MinStack st1;
    MinStack st2;

    // Перенос элементов из первого стека во второй
    void transfer()
    {
        while (!st1.empty())
        {
            st2.push(st1.pop());
        }
    }

public:
    // Добавление элемента в очередь
    void push(int value)
    {
        st1.push(value);
    }

    // Извлечение первого элемента очереди
    int pop()
    {
        if (st2.empty())
        {
            transfer();
        }

        if (st2.empty())
        {
            throw runtime_error("Queue is empty");
        }

        return st2.pop();
    }

    // Получение минимума очереди
    int getMin() const
    {
        if (st1.empty() && st2.empty())
        {
            throw runtime_error("Queue is empty");
        }

        if (st1.empty())
        {
            return st2.getMin();
        }

        if (st2.empty())
        {
            return st1.getMin();
        }

        return min(st1.getMin(), st2.getMin());
    }

    // Проверка на пустоту
    bool empty() const
    {
        return st1.empty() && st2.empty();
    }
};

// Поиск минимумов всех подмассивов длины m
vector<int> findWindowMinima(const vector<int> &arr, int m)
{
    int n = arr.size();

    if (m <= 0 || m > n)
    {
        throw invalid_argument("Invalid window size");
    }

    MinQueue q;
    vector<int> result;

    // Добавляем первый подмассив длины m
    for (int i = 0; i < m; i++)
    {
        q.push(arr[i]);
    }

    result.push_back(q.getMin());

    // Сдвигаем окно на одну позицию
    for (int i = m; i < n; i++)
    {
        q.pop();
        q.push(arr[i]);

        result.push_back(q.getMin());
    }

    return result;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int n, m;

    cout << "Введите количество элементов массива: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Некорректный размер массива.\n";
        return 1;
    }

    vector<int> arr(n);

    cout << "Введите элементы массива:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << "Введите длину подмассива m: ";
    cin >> m;

    if (m <= 0 || m > n)
    {
        cout << "Некорректная длина подмассива.\n";
        return 1;
    }

    vector<int> result = findWindowMinima(arr, m);

    cout << "\nМинимумы подмассивов длины " << m << ":\n";

    for (int value : result)
    {
        cout << value << " ";
    }

    cout << endl;

    return 0;
}
