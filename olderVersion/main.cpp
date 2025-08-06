#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Edge {
    string destination;
    double distance, time, cost;
};

unordered_map<string, vector<Edge>> graph;

string toLower(const string &s) {
    string lower = s;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

void loadRoutes(const string &filename) {
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string src, dst;
        double dist, time, cost;
        ss >> src >> dst >> dist >> time >> cost;
        src = toLower(src);
        dst = toLower(dst);
        graph[src].push_back({dst, dist, time, cost});
        graph[dst].push_back({src, dist, time, cost}); // undirected
    }
}

vector<string> suggestCities(const string& prefix) {
    string lowerPrefix = toLower(prefix);
    vector<string> suggestions;
    for (auto& pair : graph) {
        if (pair.first.find(lowerPrefix) == 0) {
            suggestions.push_back(pair.first);
        }
    }
    return suggestions;
}

string inputCity(const string& prompt) {
    string partial;
    while (true) {
        cout << prompt;
        cin >> partial;
        partial = toLower(partial);

        vector<string> matches = suggestCities(partial);

        if (matches.empty()) {
            cout << "No cities found starting with '" << partial << "'. Try again.\n";
        } else if (matches.size() == 1) {
            cout << "Auto-selected: " << matches[0] << "\n";
            return matches[0];
        } else {
            cout << "Did you mean:\n";
            for (const string& s : matches)
                cout << "- " << s << "\n";
            cout << "Enter full city name from the list above: ";
            cin >> partial;
            partial = toLower(partial);
            if (graph.count(partial)) return partial;
            else cout << "City not found. Try again.\n";
        }
    }
}

struct Node {
    double priority;
    string city;
    bool operator>(const Node &other) const { return priority > other.priority; }
};

vector<string> dijkstra(string src, string dst, string mode,
                        double &totalDistance, double &totalTime, double &totalCost,
                        double w_dist = 0.4, double w_time = 0.3, double w_cost = 0.3) {

    unordered_map<string, double> dist;
    unordered_map<string, string> parent;
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    for (auto &entry : graph)
        dist[entry.first] = 1e9;

    dist[src] = 0;
    pq.push({0, src});

    auto getWeight = [&](const Edge &e) -> double {
        if (mode == "distance") return e.distance;
        if (mode == "time") return e.time;
        if (mode == "cost") return e.cost;
        return w_dist * e.distance + w_time * e.time + w_cost * e.cost; // multi
    };

    while (!pq.empty()) {
        auto [currDist, city] = pq.top(); pq.pop();
        if (city == dst) break;
        for (auto &e : graph[city]) {
            double weight = getWeight(e);
            if (dist[city] + weight < dist[e.destination]) {
                dist[e.destination] = dist[city] + weight;
                parent[e.destination] = city;
                pq.push({dist[e.destination], e.destination});
            }
        }
    }

    vector<string> path;
    if (dist[dst] == 1e9) return path; // No path

    for (string at = dst; at != src; at = parent[at])
        path.push_back(at);
    path.push_back(src);
    reverse(path.begin(), path.end());

    // Calculate all actual values
    totalDistance = totalTime = totalCost = 0;
    for (int i = 0; i < path.size() - 1; ++i) {
        for (auto &e : graph[path[i]]) {
            if (e.destination == path[i + 1]) {
                totalDistance += e.distance;
                totalTime += e.time;
                totalCost += e.cost;
                break;
            }
        }
    }

    return path;
}

void printPath(const vector<string> &path, double d, double t, double c, string label) {
    cout << fixed << setprecision(2);
    cout << "\n=> " << label << " PATH\n";
    for (auto &city : path) cout << city << " ";
    cout << "\n=> Total Distance: " << d << " km\n";
    cout << "=> Total Time: " << t << " hours\n";
    cout << "=> Total Cost: Rs. " << c << "\n";
}

void listCities() {
    cout << "\nAvailable cities in the map:\n";
    int count = 0;
    for (auto &pair : graph) {
        cout << "- " << pair.first << "\n";
        count++;
        if (count % 10 == 0) cout << endl;
    }
    cout << endl;
}

int main() {
    loadRoutes("routes.txt");

    listCities();

    string src = inputCity("Enter source city: ");
    string dst = inputCity("Enter destination city: ");

    if (!graph.count(src) || !graph.count(dst)) {
        cout << "Source or destination not found in map.\n";
        return 0;
    }

    cout << "Choose travel priority:\n";
    cout << "1. Fastest (time)\n";
    cout << "2. Cost effective (cost)\n";
    cout << "3. Shortest distance\n";
    cout << "4. Balanced (multi-factor)\n";
    int choice;
    cin >> choice;

    string mode;
    double w1 = 0.4, w2 = 0.3, w3 = 0.3;
    if (choice == 1) mode = "time";
    else if (choice == 2) mode = "cost";
    else if (choice == 3) mode = "distance";
    else {
        mode = "multi";
        cout << "Enter weights for distance time cost (sum = 1), e.g. 0.3 0.5 0.2: ";
        cin >> w1 >> w2 >> w3;
        if (abs(w1 + w2 + w3 - 1.0) > 0.01) {
            cout << "Weights must sum up to 1.0. Please try again.\n";
            return 0;
        }
    }

    double dist, time, cost;
    vector<string> path = dijkstra(src, dst, mode, dist, time, cost, w1, w2, w3);

    if (path.empty()) {
        cout << "No path found from " << src << " to " << dst << ".\n";
        return 0;
    }

    string label = (mode == "multi") ? "Balanced" : (mode == "time" ? "Fastest" : (mode == "cost" ? "Cost Effective" : "Shortest"));
    printPath(path, dist, time, cost, label);

    return 0;
}
