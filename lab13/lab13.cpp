#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

// Структура для хранения ребра (используется в Краскале)
struct Edge {
    int u, v;
    double w;
    // Перегрузка оператора для сортировки рёбер по весу
    bool operator<(const Edge& o) const { return w < o.w; }
};

// Система непересекающихся множеств (DSU) для Краскала
class DSU {
    vector<int> p, r; // p - предки, r - ранги (глубина) деревьев
public:
    DSU(int n) : p(n), r(n, 0) { 
        for (int i = 0; i < n; ++i) p[i] = i; // Изначально каждый сам себе родитель
    }
    // Поиск корня с сжатием путей
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    
    // Объединение двух множеств
    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false; // Уже в одной компоненте связности (будет цикл)
        
        // Объединяем меньшее дерево к большему
        if (r[rx] < r[ry]) swap(rx, ry);
        p[ry] = rx; 
        if (r[rx] == r[ry]) r[rx]++;
        return true; // Объединение успешно
    }
};

// Класс графа
class Graph {
    int V;
    vector<vector<double>> adj; // Матрица смежности (для Прима)
    vector<Edge> edges;         // Список рёбер (для Краскала)

public:
    Graph(int v) : V(v), adj(v, vector<double>(v, 0.0)) {}

    // Добавление неориентированного ребра с вещественным весом
    void addEdge(int u, int v, double w) {
        adj[u][v] = adj[v][u] = w;
        edges.push_back({u, v, w});
    }

    // ==========================================
    // АЛГОРИТМ ПРИМА (с priority_queue, для дробных весов)
    // ==========================================
    double prim() {
        vector<bool> inMST(V, false); // Посещена ли вершина
        // Min-heap: хранит пары {вес, вершина}
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
        double total = 0;
        
        pq.push({0.0, 0}); // Начинаем с вершины 0
        
        while (!pq.empty()) {
            auto [w, u] = pq.top(); pq.pop(); // Извлекаем ребро с минимальным весом
            
            if (inMST[u]) continue; // Если вершина уже в дереве, пропускаем
            inMST[u] = true; 
            total += w; // Добавляем вес к общей сумме
            
            // Обновляем соседей
            for (int v = 0; v < V; ++v)
                if (adj[u][v] > 0 && !inMST[v]) pq.push({adj[u][v], v});
        }
        return total;
    }

    // ==========================================
    // АЛГОРИТМ КРАСКАЛА (с DSU)
    // ==========================================
    double kruskal(vector<Edge> e) {
        sort(e.begin(), e.end()); // Сортируем рёбра по возрастанию веса
        DSU dsu(V); 
        double total = 0; 
        int used = 0; // Счетчик добавленных рёбер
        
        for (auto& edge : e) {
            if (dsu.unite(edge.u, edge.v)) { // Если не образует цикл
                total += edge.w;
                if (++used == V - 1) break; // В MST всегда V-1 ребер
            }
        }
        return total;
    }

    // ==========================================
    // ВТОРОЕ МИНИМАЛЬНОЕ MST (Доп. задание 12 варианта)
    // ==========================================
    double secondMST() {
        double first = kruskal(edges); // Вес первого MST
        double second = 1e9; // Ищем минимальное из оставшихся
        
        // Перебираем каждое ребро и пробуем построить MST без него
        for (size_t i = 0; i < edges.size(); ++i) {
            vector<Edge> temp = edges;
            temp.erase(temp.begin() + i); // Удаляем i-е ребро
            
            double cur = kruskal(temp);
            // Если граф остался связным и вес больше первого
            if (cur > first && cur < second) second = cur;
        }
        return second;
    }
};

int main() {
    cout << fixed << setprecision(2); // Вывод дробных чисел
    
    // Тест 1: Прим и 2-е MST (граф с дробными весами)
    Graph g(5);
    g.addEdge(0, 1, 2.5); g.addEdge(0, 2, 5.1); g.addEdge(1, 2, 1.8);
    g.addEdge(1, 3, 6.0); g.addEdge(2, 3, 2.2); g.addEdge(2, 4, 3.7); g.addEdge(3, 4, 1.1);
    
    cout << "Prim MST: " << g.prim() << "\n";
    cout << "Second MST: " << g.secondMST() << "\n\n";

    // Тест 2: Задача про прокладку сетей между городами (Часть 3)
    Graph cities(6);
    cities.addEdge(0, 1, 4); cities.addEdge(0, 2, 3); cities.addEdge(1, 2, 2);
    cities.addEdge(1, 3, 2); cities.addEdge(2, 4, 3); cities.addEdge(3, 4, 5); cities.addEdge(4, 5, 5);
    
    cout << "Network Task (Min cost): " << cities.prim() << "\n";
    return 0;
}