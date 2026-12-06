#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <algorithm>

using namespace std;

// АЛГОРИТМ КМП
// Построение префикс-функции
vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.length();
    vector<int> pi(m, 0);
    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

// Поиск всех вхождений
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

// 12 вариант: Наибольшее совпадение с префиксом
// (то есть найти самый длинный префикс образца, который есть в тексте)
string longestPrefixMatch(const string& text, const string& pattern) {
    int n = text.length();
    int m = pattern.length();
    int maxMatchLen = 0;

    for (int len = 1; len <= m; len++) {
        string prefix = pattern.substr(0, len);
        if (kmpSearch(text, prefix).size() > 0) {
            maxMatchLen = len;
        }
    }
    return pattern.substr(0, maxMatchLen);
}

// STL (Обзор)
void demonstrateSTL() {
    cout << "\n=== Part 2: STL (Most Frequent Word) ===\n";
    string text = "apple banana apple orange banana apple";
    cout << "Text: " << text << "\n";

    // Используем map для подсчета частоты слов и stringstream для разбиения на слова
    map<string, int> wordCount;
    stringstream ss(text);
    string word;

    while (ss >> word) {
        wordCount[word]++;
    }

    // Находим самое частое слово
    string mostFrequent;
    int maxCount = 0;
    for (const auto& pair : wordCount) {
        if (pair.second > maxCount) {
            maxCount = pair.second;
            mostFrequent = pair.first;
        }
    }

    cout << "Most frequent word: '" << mostFrequent << "' (found " << maxCount << " times)\n";
}

int main() {
    cout << "--- Part 1: KMP Algorithm (Variant 12) ---\n";
    string text = "ababaababcabab";
    string pattern = "abab";
    
    cout << "Text: " << text << "\n";
    cout << "Pattern: " << pattern << "\n";
    
    vector<int> positions = kmpSearch(text, pattern);
    cout << "Found at positions: ";
    for (int pos : positions) cout << pos << " ";
    cout << "\n";

    // Проверка работы 12 варианта
    string longestPrefix = longestPrefixMatch(text, pattern);
    cout << "Longest prefix of pattern found in text: '" << longestPrefix << "'\n";

    // Часть 2
    demonstrateSTL();

    return 0;
}