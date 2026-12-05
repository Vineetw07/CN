#include <iostream>

using namespace std;

int main() {
    int n;
    cout << "Enter number of router nodes: ";
    if (!(cin >> n) || n <= 0) {
        return 0;
    }

    int adj[20][20];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    int connections;
    cout << "Enter number of adjacency connections (links): ";
    cin >> connections;

    for (int k = 0; k < connections; k++) {
        int u, v;
        cout << "Enter connection " << k + 1 << " (u v): ";
        cin >> u >> v;
        if (u >= 0 && u < n && v >= 0 && v < n && u != v) {
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
    }

    int src;
    cout << "\nEnter Source Router (0 to " << n - 1 << "): ";
    cin >> src;

    int dist[20];
    int next_hop[20];

    for (int i = 0; i < n; i++) {
        dist[i] = 16;
        next_hop[i] = -1;
    }

    dist[src] = 0;
    next_hop[src] = src;

    for (int v = 0; v < n; v++) {
        if (adj[src][v] == 1) {
            dist[v] = 1;
            next_hop[v] = v;
        }
    }

    for (int step = 1; step < n - 1; step++) {
        for (int u = 0; u < n; u++) {
            if (dist[u] < 16) {
                for (int v = 0; v < n; v++) {
                    if (adj[u][v] == 1) {
                        if (dist[u] + 1 < dist[v]) {
                            dist[v] = dist[u] + 1;
                            if (dist[v] > 15) {
                                dist[v] = 16;
                                next_hop[v] = -1;
                            } else {
                                if (u == src) {
                                    next_hop[v] = v;
                                } else {
                                    next_hop[v] = next_hop[u];
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (dist[i] > 15) {
            dist[i] = 16;
            next_hop[i] = -1;
        }
    }

    cout << "\n------------------------------------------------------------\n";
    cout << "RIP ROUTING TABLE (Source Router: R" << src << ")\n";
    cout << "Metric: HOP COUNT ONLY (Max: 15 hops, 16 = Infinity/Unreachable)\n";
    cout << "------------------------------------------------------------\n";
    cout << "Destination\tNext Hop\tMetric (Hops)\tStatus\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << "R" << i << "\t\t";
        if (i == src) {
            cout << "Direct\t\t0\t\tConnected\n";
        } else if (dist[i] >= 16 || next_hop[i] == -1) {
            cout << "None\t\t16\t\tUnreachable\n";
        } else {
            cout << "R" << next_hop[i] << "\t\t" << dist[i] << "\t\tReachable\n";
        }
    }
    cout << "------------------------------------------------------------\n";

    return 0;
}
