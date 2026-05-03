#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

const int MAXN = 20;


int safeInputInt(int minVal, int maxVal) {
    int val;
    while (true) {
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        else {
            cout << "Помилка! Введіть число від " << minVal << " до " << maxVal << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    cout << "Перетворення матриці суміжності у К-список \n\n";

    int n;
    cout << "Введіть кількість вершин графа (2.." << MAXN << "): ";
    n = safeInputInt(2, MAXN);

    cout << "Граф орієнтований? (1 - так, 0 - ні): ";
    bool oriented = (safeInputInt(0, 1) == 1);

    int A[MAXN][MAXN];
    cout << "\nВведіть матрицю суміжності (" << n << "x" << n << "), кожен елемент 0 або 1:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << "A[" << i + 1 << "][" << j + 1 << "] = ";
            A[i][j] = safeInputInt(0, 1);
        }
    }

    // Перевірки  матриці 
    bool ok = true;
    // Для неорієнтованого  відсутність петель  та симетричність
    if (!oriented) {
        for (int i = 0; i < n; ++i) {
            if (A[i][i] != 0) {
                cout << "Помилка: у неорієнтованому графі не повинно бути петель "
                    << "(A[" << i + 1 << "][" << i + 1 << "] = 1).\n";
                ok = false;
            }
        }
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (A[i][j] != A[j][i]) {
                    cout << "Помилка: матриця повинна бути симетричною між "
                        << "[" << i + 1 << "][" << j + 1 << "] і [" << j + 1 << "]["
                        << i + 1 << "].\n";
                    ok = false;
                }
            }
        }
    }

    if (!ok) {
        cout << "\nМатриця введена некоректно. Програма завершує роботу.\n";
        return 0;
    }

    cout << "\nМатриця суміжності (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) cout << A[i][j] << " ";
        cout << "\n";
    }

    //  будова списків і додаткових структур 
    vector<vector<int>> adj(n);
    vector<pair<int, int>> edges;
    vector<int> indeg(n, 0), outdeg(n, 0), deg(n, 0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (A[i][j] == 1) {
                adj[i].push_back(j);
                outdeg[i] += 1;
                indeg[j] += 1;
                // edges:
                if (oriented) {
                    edges.emplace_back(i + 1, j + 1);
                }
                else {

                    if (i < j) edges.emplace_back(i + 1, j + 1);
                }
            }
        }
    }

    if (!oriented) {
        // неор графа степінь  = сума по рядку
        for (int i = 0; i < n; ++i) {
            int s = 0;
            for (int j = 0; j < n; ++j) s += A[i][j];
            deg[i] = s;
        }
    }


    cout << "\nК-список (перелік ребер):\n";
    if (edges.empty()) {
        cout << "- (ребер немає)\n";
    }
    else {
        for (size_t k = 0; k < edges.size(); ++k) {    //тут виводжу к Список
            cout << "(" << edges[k].first << "," << edges[k].second << ")";
            if (k + 1 < edges.size()) cout << "  ";
        }
        cout << "\n";
    }

    // Вивід К-списку у вигляді списків суміжності 
    cout << "\nК-список у вигляді списків суміжності:\n";
    for (int i = 0; i < n; ++i) {
        cout << (i + 1) << ": ";
        if (adj[i].empty()) {
            cout << "-\n";
        }
        else {
            for (size_t k = 0; k < adj[i].size(); ++k) {
                cout << (adj[i][k] + 1);
                if (k + 1 < adj[i].size()) cout << ", ";
            }
            cout << "\n";
        }
    }

        //  ступені, ізольовані вершини 
        cout << "\nІнформація по вершинах:\n";
    bool anyIsolated = false;
    for (int i = 0; i < n; ++i) {
        if (oriented) {
            cout << "Вершина " << (i + 1)
                << ": outdeg = " << outdeg[i]
                << ", indeg = " << indeg[i];
                if (indeg[i] == 0 && outdeg[i] == 0) {
                    cout << "  (ізольована)";
                    anyIsolated = true;
                }
                cout << "\n";
        }
        else {
            cout << "Вершина " << (i + 1)
                << ": degree = " << deg[i];
            if (deg[i] == 0) {
                cout << "  (ізольована)";
                anyIsolated = true;
            }
            cout << "\n";
        }
    }
    if (!anyIsolated) cout << "(ізольованих вершин немає)\n";

    cout << "\nГотово. Перетворення виконано успішно.\n";
    return 0;
}