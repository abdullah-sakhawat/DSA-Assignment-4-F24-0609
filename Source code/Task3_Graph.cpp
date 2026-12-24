#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int V = 7;

string locations[V] = {
    "Main Chowk",
    "Ibne Seena Hospital",
    "Dawn Public School & College",
    "Markazi Jamia Masjid",
    "Government Graveyard KTS",
    "Akhter Nawaz Khan Shaheed Cricket Stadium",
    "Public Library Khalabat"
};

struct Edge {
    int destination;
    double weight;
    Edge* next;
};

Edge* graph[V];

void addEdge(int u, int v, double weight) {
    Edge* first = new Edge;
    first->destination = v;
    first->weight = weight;
    first->next = graph[u];
    graph[u] = first;

    Edge* second = new Edge;
    second->destination = u;
    second->weight = weight;
    second->next = graph[v];
    graph[v] = second;
}

void displayGraph() {
    cout << "\n--- GRAPH ADJACENCY LIST ---\n";

    for (int i = 0; i < V; i++) {
        cout << "\n" << i << " - " << locations[i] << "\n";

        Edge* current = graph[i];

        while (current != NULL) {
            cout << "    -> " << locations[current->destination]
                 << " (" << current->weight << " km)\n";

            current = current->next;
        }
    }
}

// Visit adjacent vertices alphabetically
void getSortedNeighbors(int vertex, int neighbors[], int &count) {
    count = 0;

    Edge* current = graph[vertex];

    while (current != NULL) {
        neighbors[count++] = current->destination;
        current = current->next;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (locations[neighbors[i]] >
                locations[neighbors[j]]) {

                int temp = neighbors[i];
                neighbors[i] = neighbors[j];
                neighbors[j] = temp;
            }
        }
    }
}

void BFS(int start) {
    bool visited[V] = {false};
    int queue[V];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS Traversal: ";

    while (front < rear) {
        int current = queue[front++];

        cout << locations[current] << " -> ";

        int neighbors[V];
        int count;

        getSortedNeighbors(current, neighbors, count);

        for (int i = 0; i < count; i++) {
            int next = neighbors[i];

            if (!visited[next]) {
                visited[next] = true;
                queue[rear++] = next;
            }
        }
    }

    cout << "END\n";
}

void DFSUtil(int vertex, bool visited[]) {
    visited[vertex] = true;

    cout << locations[vertex] << " -> ";

    int neighbors[V];
    int count;

    getSortedNeighbors(vertex, neighbors, count);

    for (int i = 0; i < count; i++) {
        int next = neighbors[i];

        if (!visited[next])
            DFSUtil(next, visited);
    }
}

void DFS(int start) {
    bool visited[V] = {false};

    cout << "\nDFS Traversal: ";

    DFSUtil(start, visited);

    cout << "END\n";
}

void freeGraph() {
    for (int i = 0; i < V; i++) {
        Edge* current = graph[i];

        while (current != NULL) {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }

        graph[i] = NULL;
    }
}

int main() {
    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "              ASSIGNMENT 4\n";
    cout << "========================================\n";
    cout << "Student Name: Abdullah Sakhawat\n";
    cout << "Roll Number: F24-0609\n";
    cout << "Assignment: Graph Implementation\n";
    cout << "Date and Time: " << asctime(localTime);
    cout << "========================================\n";

    for (int i = 0; i < V; i++)
        graph[i] = NULL;

    cout << "\n--- VERTEX INFORMATION ---\n";

    for (int i = 0; i < V; i++)
        cout << "Vertex " << i << ": " << locations[i] << endl;

    cout << "\n--- ADDING ROAD CONNECTIONS ---\n";
    cout << "Travel Mode: Driving\n";

    addEdge(0, 1, 0.83);
    cout << "Main Chowk <-> Ibne Seena Hospital: 0.83 km\n";

    addEdge(0, 2, 0.51);
    cout << "Main Chowk <-> Dawn Public School & College: 0.51 km\n";

    addEdge(0, 3, 1.01);
    cout << "Main Chowk <-> Markazi Jamia Masjid: 1.01 km\n";

    addEdge(0, 4, 1.15);
    cout << "Main Chowk <-> Government Graveyard KTS: 1.15 km\n";

    addEdge(1, 2, 0.72);
    cout << "Ibne Seena Hospital <-> Dawn Public School & College: 0.72 km\n";

    addEdge(1, 5, 0.69);
    cout << "Ibne Seena Hospital <-> Cricket Stadium: 0.69 km\n";

    addEdge(2, 3, 1.49);
    cout << "Dawn Public School & College <-> Markazi Jamia Masjid: 1.49 km\n";

    addEdge(3, 6, 0.91);
    cout << "Markazi Jamia Masjid <-> Public Library Khalabat: 0.91 km\n";

    addEdge(4, 5, 1.59);
    cout << "Government Graveyard KTS <-> Cricket Stadium: 1.59 km\n";

    addEdge(5, 6, 0.28);
    cout << "Cricket Stadium <-> Public Library Khalabat: 0.28 km\n";

    displayGraph();

    cout << "\n--- GRAPH TRAVERSALS ---\n";
    cout << "Starting Vertex: 2 (Dawn Public School & College)\n";

    BFS(2);
    DFS(2);

    cout << "\n========================================\n";
    cout << "          TASK 3 COMPLETED\n";
    cout << "========================================\n";

    freeGraph();

    return 0;
}









