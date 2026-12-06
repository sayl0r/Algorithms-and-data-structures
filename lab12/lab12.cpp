#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

class Graph {
private:
    int V;
    // Список смежности: pair<сосед, вес>
    vector<vector<pair<int, int>>> adj;

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }

    // Поскольку у нас неориентированный граф (по умолчанию), добавляем в обе стороны
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    // АЛГОРИТМ ДЕЙКСТРЫ
    // Оптимизированная версия с priority_queue
    void dijkstra(int start) {
        // dist - расстояния, prev - предки для восстановления пути
        vector<int> dist(V, INT_MAX);
        vector<int> prev(V, -1);
        
        // Приоритетная очередь хранит пары {расстояние, вершина}
        // Используем greater, чтобы на вершине был минимальный элемент (min-heap)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[start] = 0;
        pq.push({0, start});
        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            // Если мы уже нашли путь короче, пропускаем
            if (d > dist[u]) continue;
            
            for (auto edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;

                // Релаксация
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // Вывод результатов
        cout << "=== Dijkstra (from vertex " << start << ") ===\n";
        for (int i = 0; i < V; i++) {
            cout << "To " << i << ": ";
            if (dist[i] == INT_MAX) {
                cout << "INF\n";
                continue;
            }
            cout << dist[i] << " (path: ";
            printPath(prev, start, i);
            cout << ")\n";
        }
    }

    // Вспомогательная функция для Дейкстры (восстановление пути)
    void printPath(const vector<int>& prev, int start, int end) {
        vector<int> path;
        for (int at = end; at != -1; at = prev[at]) {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
    }

    // АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА
    void floydWarshall() {
        // Инициализация матриц
        vector<vector<int>> dist(V, vector<int>(V, INT_MAX));
        vector<vector<int>> next(V, vector<int>(V, -1));

        for (int i = 0; i < V; i++) {
            dist[i][i] = 0;
            for (auto edge : adj[i]) {
                dist[i][edge.first] = edge.second;
                next[i][edge.first] = edge.first;
            }
        }

        // Основной цикл
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX) {
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                            next[i][j] = next[i][k];
                        }
                    }
                }
            }
        }

        // Вывод всех путей
        cout << "\n=== Floyd-Warshall (All Pairs) ===\n";
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j) continue;
                if (dist[i][j] == INT_MAX) {
                    cout << i << " -> " << j << ": No path\n";
                } else {
                    cout << i << " -> " << j << ": dist=" << dist[i][j] << " (path: ";
                    vector<int> path;
                    int curr = i;
                    path.push_back(curr);
                    while (curr != j) {
                        curr = next[curr][j];
                        path.push_back(curr);
                    }
                    for (int v : path) cout << v << " ";
                    cout << ")\n";
                }
            }
        }
    }
};

int main() {
    Graph g(5);

    // Добавляем ребра
    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 2);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 1);

    // Запускаем Дейкстру от 0 вершины
    g.dijkstra(0);

    // Запускаем Флойда
    g.floydWarshall();

    return 0;
}