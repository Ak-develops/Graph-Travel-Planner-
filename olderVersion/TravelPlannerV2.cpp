#include <bits/stdc++.h>
using namespace std;

struct Edge {
    string dest;
    double distance, time, cost;
};

class Graph {
    unordered_map<string, vector<Edge>> adj;

public:
    void addEdge(const string& src, const string& dest, double distance, double time, double cost) {
        adj[src].push_back({dest, distance, time, cost});
        adj[dest].push_back({src, distance, time, cost}); // bidirectional
    }

    bool cityExists(const string& city) {
        return adj.find(city) != adj.end();
    }

    vector<string> getCities() {
        vector<string> cities;
        for (auto& p : adj) cities.push_back(p.first);
        return cities;
    }

    vector<pair<vector<string>, double>> dijkstra(const string& src, const string& dest, const string& mode) {
        if (!cityExists(src) || !cityExists(dest)) return {};

        unordered_map<string, double> dist;
        unordered_map<string, string> parent;
        auto weight = [&](Edge e) {
            if (mode == "distance") return e.distance;
            if (mode == "time") return e.time;
            if (mode == "cost") return e.cost;
            return 0.4 * e.distance + 0.3 * e.time + 0.3 * e.cost; // multi
        };

        for (auto& [city, _] : adj) dist[city] = 1e9;
        dist[src] = 0;
        priority_queue<pair<double, string>, vector<pair<double, string>>, greater<>> pq;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            for (auto& e : adj[u]) {
                double w = weight(e);
                if (dist[u] + w < dist[e.dest]) {
                    dist[e.dest] = dist[u] + w;
                    parent[e.dest] = u;
                    pq.push({dist[e.dest], e.dest});
                }
            }
        }

        if (dist[dest] == 1e9) return {};

        vector<string> path;
        for (string at = dest; at != src; at = parent[at]) path.push_back(at);
        path.push_back(src);
        reverse(path.begin(), path.end());

        return {{path, dist[dest]}};
    }

    vector<pair<vector<string>, double>> findViaPaths(const string& src, const string& dest, vector<string> stops, const string& mode) {
        vector<pair<vector<string>, double>> results;
        sort(stops.begin(), stops.end());
        do {
            string current = src;
            vector<string> fullPath;
            double total = 0;
            bool valid = true;

            for (string& stop : stops) {
                auto segment = dijkstra(current, stop, mode);
                if (segment.empty()) { valid = false; break; }
                vector<string> segPath = segment[0].first;
                segPath.erase(segPath.begin());
                fullPath.insert(fullPath.end(), segPath.begin(), segPath.end());
                total += segment[0].second;
                current = stop;
            }

            if (!valid) continue;

            auto lastSegment = dijkstra(current, dest, mode);
            if (lastSegment.empty()) continue;

            vector<string> segPath = lastSegment[0].first;
            segPath.erase(segPath.begin());
            fullPath.insert(fullPath.begin(), src);
            fullPath.insert(fullPath.end(), segPath.begin(), segPath.end());
            total += lastSegment[0].second;

            results.push_back({fullPath, total});

        } while (next_permutation(stops.begin(), stops.end()));

        sort(results.begin(), results.end(), [&](auto& a, auto& b) {
            return a.second < b.second;
        });

        if (results.size() > 3) results.resize(3);
        return results;
    }

    void loadFromFile(const string& filename) {
        ifstream in(filename);
        string src, dest;
        double dist, time, cost;
        while (in >> src >> dest >> dist >> time >> cost) {
            addEdge(src, dest, dist, time, cost);
        }
        in.close();
    }
};

int main() {
    Graph g;
    g.loadFromFile("routes.txt");

    cout << "Available cities: \n";
    for (auto& c : g.getCities()) cout << c <<endl;
    cout << "\n";

    string src, dest, mode;
    cout << "Enter source city: "; cin >> src;
    cout << "Enter destination city: "; cin >> dest;

    if (!g.cityExists(src) || !g.cityExists(dest)) {
        cout << "One or both cities are not in the map.\n";
        return 0;
    }

    cout << "Choose mode (distance/time/cost/multi): "; cin >> mode;
    if(mode=="multi"){
        cout<<"in multi mode -> Multi criteria are taken in consideration distane*0.4 ,time*0.3,cost*0.3"<<endl<<endl;
    }
    int n;
    cout << "Enter number of via cities (0-2): ";
    cin >> n;
    vector<string> vias(n);
    for (int i = 0; i < n; ++i) {
        cout << "Enter via city " << (i+1) << ": ";
        cin >> vias[i];
        if (!g.cityExists(vias[i])) {
            cout << "City " << vias[i] << " not in map.\n";
            return 0;
        }
    }

    vector<pair<vector<string>, double>> paths;
    if (n == 0) paths = g.dijkstra(src, dest, mode);
    else paths = g.findViaPaths(src, dest, vias, mode);

    if (paths.empty()) {
        cout << "No path found.\n";
        return 0;
    }

    cout << "\nTop " << paths.size() << " paths:\n";
    for (auto& [path, cost] : paths) {
        for (auto& city : path) cout << city << " ";
        if (mode == "time")
            cout << "=> Total travel time: " << cost << " hours\n";
            else if (mode == "cost")
                cout << "=> Total cost: ₹" << cost << "\n";
            else if (mode == "distance")
                cout << "=> Total distance: " << cost << " km\n";
            else
                cout << "=> Combined score (multi): " << cost << "\n";

                }

    return 0;
}