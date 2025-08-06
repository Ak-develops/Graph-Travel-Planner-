#include <bits/stdc++.h>
using namespace std;

struct Edge {
    string dest;
    int distance;
    int time;
    int cost;
};

class Graph {
public:
    unordered_map<string, vector<Edge>> adj;

    void addEdge(const string& src, const string& dest, int dist, int time, int cost) {
        adj[src].push_back({dest, dist, time, cost});
        adj[dest].push_back({src, dist, time, cost}); // undirected graph
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Failed to open file.\n";
            return;
        }

        string src, dest;
        int dist, time, cost;

        while (file >> src >> dest >> dist >> time >> cost) {
            addEdge(src, dest, dist, time, cost);
        }

        file.close();
    }

    void displayGraph() {
        for (auto& [node, edges] : adj) {
            cout << node << " => ";
            for (auto& edge : edges) {
                cout << "(" << edge.dest << ", D:" << edge.distance << ", T:" << edge.time << ", C:" << edge.cost << ") ";
            }
            cout << "\n";
        }
    }

    void bfs(const string& start) {
        unordered_set<string> visited;
        queue<string> q;

        visited.insert(start);
        q.push(start);

        cout << "BFS from " << start << ": ";

        while (!q.empty()) {
            string current = q.front(); q.pop();
            cout << current << " ";

            for (const auto& edge : adj[current]) {
                if (visited.find(edge.dest) == visited.end()) {
                    visited.insert(edge.dest);
                    q.push(edge.dest);
                }
            }
        }
        cout << "\n";
    }

    void dfsHelper(const string& node, unordered_set<string>& visited) {
        visited.insert(node);
        cout << node << " ";

        for (const auto& edge : adj[node]) {
            if (visited.find(edge.dest) == visited.end()) {
                dfsHelper(edge.dest, visited);
            }
        }
    }

    void dfs(const string& start) {
        unordered_set<string> visited;
        cout << "DFS from " << start << ": ";
        dfsHelper(start, visited);
        cout << "\n";
    }

    void dijkstra(const string& start, const string& end, const string& mode) {
        // mode can be: "distance", "time", "cost"
        unordered_map<string, int> dist;
        unordered_map<string, string> parent;

        for (auto& [node, _] : adj) dist[node] = INT_MAX;
        dist[start] = 0;

        using pii = pair<int, string>; // (cost, node)
        priority_queue<pii, vector<pii>, greater<>> pq;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [currentCost, u] = pq.top(); pq.pop();

            for (auto& edge : adj[u]) {
                int weight = 0;
                if (mode == "distance") weight = edge.distance;
                else if (mode == "time") weight = edge.time;
                else weight = edge.cost;

                if (dist[u] + weight < dist[edge.dest]) {
                    dist[edge.dest] = dist[u] + weight;
                    parent[edge.dest] = u;
                    pq.push({dist[edge.dest], edge.dest});
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "No path found from " << start << " to " << end << ".\n";
            return;
        }

        // Reconstruct path
        vector<string> path;
        string current = end;
        while (current != start) {
            path.push_back(current);
            current = parent[current];
        }
        path.push_back(start);
        reverse(path.begin(), path.end());

        cout << "Shortest " << mode << " path: ";
        for (auto& node : path) cout << node << " ";
        cout << "\nTotal " << mode << ": " << dist[end] << "\n";
    }
};

int main() {
    Graph g;
    g.loadFromFile("routes.txt");

    cout << "Graph Loaded!\n";
    g.displayGraph();

    string src, dest;
    cout << "\nEnter source and destination: ";
    cin >> src >> dest;

    if (g.adj.find(src) == g.adj.end()) {
        cout << "Source location '" << src << "' not found on the map.\n";
        return 0;
    }

    if (g.adj.find(dest) == g.adj.end()) {
        cout << "Destination location '" << dest << "' not found on the map.\n";
        return 0;
    }

    if (src == dest) {
        cout << "You are already at the destination!\n";
        return 0;
    }

    g.bfs(src);
    g.dfs(src);

    cout << "\nChoose mode (distance/time/cost): ";
    string mode;
    cin >> mode;

    if (mode != "distance" && mode != "time" && mode != "cost") {
        cout << "Invalid mode entered. Please choose from distance/time/cost.\n";
        return 0;
    }

    g.dijkstra(src, dest, mode);

    return 0;
}

