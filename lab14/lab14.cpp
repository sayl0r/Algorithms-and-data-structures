#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ЧАСТЬ 1: ЗАДАЧА О РЮКЗАКЕ (1D + все наборы)
// Функция для нахождения всех оптимальных наборов
void printAllSets(int i, int w, int currentVal, const vector<int>& weights, 
                  const vector<int>& values, const vector<int>& dp, vector<int>& currentSet) {
    if (i < 0) {
        // Если достигли максимальной стоимости, выводим набор
        if (currentVal == dp[dp.size() - 1]) {
            cout << "{ ";
            for (int idx : currentSet) cout << idx << " ";
            cout << "}\n";
        }
        return;
    }

    // Вариант 1: не берем предмет
    printAllSets(i - 1, w, currentVal, weights, values, dp, currentSet);

    // Вариант 2: берем предмет (если влезает и улучшает результат)
    if (w >= weights[i] && currentVal + values[i] <= dp[dp.size() - 1]) {
        currentSet.push_back(i);
        printAllSets(i - 1, w - weights[i], currentVal + values[i], weights, values, dp, currentSet);
        currentSet.pop_back();
    }
}

void knapsack(int W, const vector<int>& weights, const vector<int>& values) {
    int n = weights.size();
    vector<int> dp(W + 1, 0);

    // 1D оптимизация (bottom-up)
    for (int i = 0; i < n; i++) {
        for (int w = W; w >= weights[i]; w--) {
            dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
        }
    }

    cout << "Max value (1D DP): " << dp[W] << "\n";
    cout << "All optimal sets (indices):\n";
    
    vector<int> currentSet;
    // Запускаем перебор для вывода всех наборов
    printAllSets(n - 1, W, 0, weights, values, dp, currentSet);
}

// LCS (Табличный метод + восстановление)
void lcs(const string& X, const string& Y) {
    int m = X.length();
    int n = Y.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Заполнение таблицы
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Восстановление строки
    string lcsStr = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcsStr = X[i - 1] + lcsStr;
            i--; j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    cout << "\n=== LCS ===\n";
    cout << "String X: " << X << "\n";
    cout << "String Y: " << Y << "\n";
    cout << "LCS Length: " << dp[m][n] << "\n";
    cout << "LCS: " << lcsStr << "\n";
}

int main() {
    // Тест 1: Рюкзак
    cout << "--- Part 1: Knapsack (Variant 12) ---\n";
    vector<int> weights = {2, 3, 4, 5};
    vector<int> values = {3, 4, 5, 8};
    int W = 10;
    knapsack(W, weights, values);

    // Тест 2: LCS
    cout << "\n--- Part 2: LCS ---\n";
    string X = "ABCBDAB";
    string Y = "BDCABA";
    lcs(X, Y);

    return 0;
}