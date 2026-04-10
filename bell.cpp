#include <iostream>
using namespace std;

struct Edge {
    int u, v, w;
};

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    Edge edges[50];

    cout << "Enter edges (u v weight):\n";
    for(int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    int dist[20];

    // initialize
    for(int i = 0; i < V; i++)
        dist[i] = 999;

    dist[src] = 0;

    // relax edges V-1 times
    for(int i = 0; i < V-1; i++) {
        for(int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;

            if(dist[u] != 999 && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // check negative cycle
    for(int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;

        if(dist[u] != 999 && dist[u] + w < dist[v]) {
            cout << "Negative weight cycle detected!\n";
            return 0;
        }
    }

    cout << "\nShortest distances:\n";
    for(int i = 0; i < V; i++)
        cout << "To " << i << " = " << dist[i] << endl;

    return 0;
}