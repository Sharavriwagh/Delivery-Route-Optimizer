#include <iostream>
#include <string>
#include <limits>
#include "graph.h"
#include "bfs.h"
#include "dfs.h"
#include "dijkstra.h"
#include "a_star.h"

using namespace std;

// Utility: clear bad input
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Utility: validated integer input
int getValidatedInt(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) return val;
        cout << "  Invalid input! Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
        clearInput();
    }
}

// Utility: validated double input
double getValidatedDouble(const string& prompt, double minVal) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal) return val;
        cout << "  Invalid input! Please enter a value >= " << minVal << ".\n";
        clearInput();
    }
}

// Utility: print banner
void printBanner() {
    cout << "\n=============================================\n";
    cout << "          DELIVERY ROUTE OPTIMIZER       \n";
    cout << "=============================================\n";
}

// Utility: print centered text
void printCentered(const string &text, int width = 80) {
    int padding = (width - text.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << text << "\n";
}

int main() {
    printBanner();

    int n = getValidatedInt("Enter number of cities (min 2, max 100): ", 2, 100);
    Graph g(n);

    cout << "\n--- Add Cities ---\n";
    for (int i = 0; i < n; i++) {
        string name;
        double x, y;
        cout << "\nEnter name of city " << i + 1 << ": ";
        cin >> name;
        x = getValidatedDouble("Enter x coordinate: ", -1e6);
        y = getValidatedDouble("Enter y coordinate: ", -1e6);
        g.addCity(i, name, x, y);
        cout << "City " << name << " added successfully (index " << i << ").\n";
    }

    int numEdges = getValidatedInt("\nEnter number of routes (edges): ", 1, n * (n - 1));

    cout << "\n--- Add Routes Between Cities ---\n";
    for (int i = 0; i < numEdges; i++) {
        cout << "\n--- Route " << i + 1 << " ---\n";
        int from = getValidatedInt("Enter start city index: ", 0, n - 1);
        int to   = getValidatedInt("Enter destination city index: ", 0, n - 1);

        if (from == to) {
            cout << "  Error: A city cannot have a route to itself. Try again.\n";
            i--;
            continue;
        }

        double distance = getValidatedDouble("Enter distance: ", 0.1);
        double fuel     = getValidatedDouble("Enter fuel cost: ", 0.1);
        double timeCost = getValidatedDouble("Enter time cost: ", 1);

        g.addEdge(from, to, distance, fuel, timeCost);
        cout << "Route added successfully!\n";
    }

    int choice;
    do {
        cout << "\n";
        printCentered("=============================================");
        printCentered("CHOOSE YOUR ADVENTURE");
        printCentered("=============================================");
        printCentered("1. BFS (quick exploration)");
        printCentered("2. DFS (deep exploration)");
        printCentered("3. Dijkstra (best route)");
        printCentered("4. A* (smartest search)");
        printCentered("5. Exit");
        printCentered("=============================================");

        choice = getValidatedInt("Enter your choice: ", 1, 5);

        if (choice >= 1 && choice <= 4) {
            int start = getValidatedInt("Enter start city index (0-" + to_string(n - 1) + "): ", 0, n - 1);
            int end   = getValidatedInt("Enter destination city index (0-" + to_string(n - 1) + "): ", 0, n - 1);

            if (start == end) {
                cout << "  Error: Start and destination cannot be the same.\n";
                continue;
            }

            int metric = 1; // always optimize by distance

            cout << "\nCalculating best path...\n";

            switch (choice) {
                case 1: runBFS(g, start, end); break;
                case 2: runDFS(g, start, end); break;
                case 3: runDijkstra(g, start, end, metric); break;
                case 4: runAStar(g, start, end, metric); break;
            }

            cout << "Journey completed!\n";
        }

    } while (choice != 5);

    cout << "\nThank you for using Delivery Route Optimizer!\n\n";
    return 0;
}
