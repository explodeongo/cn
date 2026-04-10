#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int graph[20][20];

    cout << "Enter adjacency matrix (use 999 for no edge):\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            cin >> graph[i][j];

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    int dist[20], visited[20];

    // initialize
    for(int i = 0; i < n; i++) {
        dist[i] = 999;
        visited[i] = 0;
    }

    dist[src] = 0;

    // Dijkstra logic
    for(int count = 0; count < n-1; count++) {
        int min = 999, u;

        // find minimum distance unvisited node
        for(int i = 0; i < n; i++) {
            if(!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        visited[u] = 1;

        // update neighbors
        for(int v = 0; v < n; v++) {
            if(!visited[v] && graph[u][v] != 999 &&
               dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nShortest distances:\n";
    for(int i = 0; i < n; i++)
        cout << "To " << i << " = " << dist[i] << endl;

    return 0;
}