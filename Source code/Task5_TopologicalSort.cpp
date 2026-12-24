#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int V = 6;

string courses[V] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Operating Systems"
};

int graph[V][V] = {0};

void addDependency(int from, int to) {
    graph[from][to] = 1;
}

void displayGraph() {
    cout << "\n--- COURSE DEPENDENCIES ---\n";

    for (int i = 0; i < V; i++) {
        cout << courses[i] << " -> ";

        bool found = false;

        for (int j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                cout << courses[j] << " | ";
                found = true;
            }
        }

        if (!found)
            cout << "No outgoing dependency";

        cout << endl;
    }
}

bool topologicalSort() {
    int indegree[V] = {0};
    int queue[V];

    int front = 0;
    int rear = 0;
    int processed = 0;

    // Calculate indegree
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (graph[i][j] == 1)
                indegree[j]++;
        }
    }

    cout << "\n--- INITIAL INDEGREES ---\n";

    for (int i = 0; i < V; i++)
        cout << courses[i] << ": " << indegree[i] << endl;

    // Add zero-indegree vertices
    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    cout << "\n--- TOPOLOGICAL SORTING ---\n";
    cout << "Processing Order: ";

    while (front < rear) {
        int current = queue[front++];

        cout << courses[current] << " -> ";
        processed++;

        for (int i = 0; i < V; i++) {
            if (graph[current][i] == 1) {
                indegree[i]--;

                if (indegree[i] == 0)
                    queue[rear++] = i;
            }
        }
    }

    cout << "END\n";

    cout << "Processed Vertices: "
         << processed << " / " << V << endl;

    if (processed == V) {
        cout << "Result: No cycle detected.\n";
        cout << "A valid topological ordering exists.\n";
        return true;
    } else {
        cout << "Result: CYCLE DETECTED!\n";
        cout << "No valid topological ordering exists.\n";
        return false;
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
    cout << "Assignment: Topological Sorting\n";
    cout << "Date and Time: " << asctime(localTime);
    cout << "========================================\n";

    // Initial directed acyclic graph

    cout << "\n--- ADDING COURSE DEPENDENCIES ---\n";

    addDependency(0, 1);
    addDependency(1, 2);
    addDependency(1, 4);
    addDependency(2, 3);
    addDependency(2, 5);
    addDependency(4, 5);

    cout << "Six dependencies added successfully.\n";

    displayGraph();

    cout << "\n========================================\n";
    cout << "PART 1: TOPOLOGICAL SORTING (DAG)\n";
    cout << "========================================\n";

    topologicalSort();

    // Introduce a cycle by reversing an existing dependency

    cout << "\n========================================\n";
    cout << "PART 2: CYCLE DETECTION\n";
    cout << "========================================\n";

    cout << "Existing dependency: Algorithms -> Operating Systems\n";
    cout << "Adding reverse dependency: Operating Systems -> Algorithms\n";

    addDependency(5, 3);

    displayGraph();

    topologicalSort();

    cout << "\n========================================\n";
    cout << "          TASK 5 COMPLETED\n";
    cout << "========================================\n";

    return 0;
}









