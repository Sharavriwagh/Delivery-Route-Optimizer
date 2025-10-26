#include "graph.h"

Graph::Graph(int n) {
    numCities = n;
    cityNames.resize(n);
    coordinates.resize(n);
    adjList.resize(n);
}

void Graph::addCity(int index, const std::string &name, double x, double y) {
    if(index >= 0 && index < numCities){
        cityNames[index] = name;
        coordinates[index] = {x, y};
    }
}

void Graph::addEdge(int from, int to, double distance, double fuelCost, double timeCost) {
    if(from >= 0 && from < numCities && to >=0 && to < numCities){
        adjList[from].push_back({to, distance, fuelCost, timeCost});
        adjList[to].push_back({from, distance, fuelCost, timeCost}); // undirected
    }
}

int Graph::getNumCities() const { return numCities; }

std::string Graph::getCityName(int index) const {
    if(index >=0 && index < numCities) return cityNames[index];
    return "";
}

const std::vector<Edge>& Graph::getNeighbors(int city) const { return adjList[city]; }

std::pair<double,double> Graph::getCityCoords(int index) const { return coordinates[index]; }
