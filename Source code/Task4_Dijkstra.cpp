#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

const int V = 7;
const int MAX_HEAP = 200;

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

struct HeapNode {
    double distance;
    int vertex;
};

class MinHeap {
private:
    HeapNode heap[MAX_HEAP];
    int size;
    int operationCount;

    bool smaller(HeapNode a, HeapNode b) {
        if (a.distance == b.distance)
            return a.vertex < b.vertex;

        return a.distance < b.distance;
    }

    void swapNodes(int a, int b) {
        HeapNode temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (smaller(heap[index], heap[parent])) {
                swapNodes(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size && smaller(heap[left], heap[smallest]))
                smallest = left;

            if (right < size && smaller(heap[right], heap[smallest]))
                smallest = right;

            if (smallest != index) {
                swapNodes(index, smallest);
                index = smallest;
            } else {
                break;
            }
        }
    }

    void showOperation(string operation) {
        operationCount++;

        if (operationCount <= 5) {
            cout << "\nHeap Operation " << operationCount
                 << ": " << operation << endl;

            display();
        }
    }

public:
    MinHeap() {
        size = 0;
        operationCount = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    void insert(double distance, int vertex) {
        if (size >= MAX_HEAP)
            return;

        heap[size].distance = distance;
        heap[size].vertex = vertex;

        heapifyUp(size);
        size++;

        showOperation("INSERT");
    }

    HeapNode extractMin() {
        HeapNode minimum = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDown(0);

        showOperation("EXTRACT MIN");

        return minimum;
    }

    void display() {
        cout << "Internal Heap Array:\n";

        if (size == 0) {
            cout << "EMPTY\n";
            return;
        }

        for (int i = 0; i < size; i++) {
            cout << "[" << heap[i].vertex
                 << ", " << fixed << setprecision(2)
                 << heap[i].distance << "] ";

        }

        cout << endl;
    }
};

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

void dijkstra(int start, int destination) {
    double distance[V];
    int predecessor[V];

    for (int i = 0; i < V; i++) {
        distance[i] = 1e9;
        predecessor[i] = -1;
    }

    MinHeap minHeap;

    distance[start] = 0;
    minHeap.insert(0, start);

    cout << "\n--- DIJKSTRA ALGORITHM ---\n";
    cout << "Starting Vertex: " << start
         << " (" << locations[start] << ")\n";

    while (!minHeap.isEmpty()) {
        HeapNode current = minHeap.extractMin();

        int u = current.vertex;

        // Ignore outdated heap entries
        if (current.distance > distance[u])
            continue;

        Edge* edge = graph[u];

        while (edge != NULL) {
            int v = edge->destination;
            double newDistance = distance[u] + edge->weight;

            if (newDistance < distance[v]) {
                distance[v] = newDistance;
                predecessor[v] = u;

                minHeap.insert(newDistance, v);
            }

            edge = edge->next;
        }
    }

    cout << "\n--- SHORTEST DISTANCES ---\n";

    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << " - "
             << locations[i] << " : ";

        if (distance[i] >= 1e9)
            cout << "Unreachable\n";
        else
            cout << fixed << setprecision(2)
                 << distance[i] << " km\n";
    }

    cout << "\n--- SHORTEST PATH ---\n";

    cout << "Destination: " << destination
         << " (" << locations[destination] << ")\n";

    if (distance[destination] >= 1e9) {
        cout << "Destination is unreachable.\n";
    } else {
        int path[V];
        int count = 0;

        int current = destination;

        while (current != -1 && count < V) {
            path[count++] = current;
            current = predecessor[current];
        }

        cout << "Path: ";

        for (int i = count - 1; i >= 0; i--) {
            cout << locations[path[i]];

            if (i > 0)
                cout << " -> ";
        }

        cout << "\nTotal Distance: "
             << fixed << setprecision(2)
             << distance[destination] << " km\n";
    }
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
    cout << "Assignment: Dijkstra Shortest Path\n";
    cout << "Date and Time: " << asctime(localTime);
    cout << "========================================\n";

    for (int i = 0; i < V; i++)
        graph[i] = NULL;

    cout << "\n--- ADDING ROAD CONNECTIONS ---\n";

    addEdge(0, 1, 0.83);
    addEdge(0, 2, 0.51);
    addEdge(0, 3, 1.01);
    addEdge(0, 4, 1.15);
    addEdge(1, 2, 0.72);
    addEdge(1, 5, 0.69);
    addEdge(2, 3, 1.49);
    addEdge(3, 6, 0.91);
    addEdge(4, 5, 1.59);
    addEdge(5, 6, 0.28);

    cout << "10 road connections added successfully.\n";
    cout << "Travel Mode: Driving\n";

    cout << "\n--- MIN-HEAP INFORMATION ---\n";
    cout << "Custom array-based binary min-heap.\n";
    cout << "Smaller distance has higher priority.\n";
    cout << "Equal distances: smaller vertex number first.\n";

    dijkstra(2, 5);

    cout << "\n--- MIN-HEAP IMPORTANCE ---\n";
    cout << "A min-heap quickly selects the smallest distance.\n";
    cout << "It reduces the time needed to select the next vertex.\n";
    cout << "It makes shortest-path calculations more efficient.\n";
    cout << "It is useful for graphs with many vertices and edges.\n";

    cout << "\n========================================\n";
    cout << "          TASK 4 COMPLETED\n";
    cout << "========================================\n";

    freeGraph();

    return 0;
}









