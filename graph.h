#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <utility>

struct Edge {
    int to;
    double distance;
    double fuelCost;
    double timeCost;   // in minutes or hours
};

class Graph {
private:
    int numCities;
    std::vector<std::string> cityNames;
    std::vector<std::pair<double,double>> coordinates; // x,y for A*
    std::vector<std::vector<Edge>> adjList;

public:
    Graph(int n);

    void addCity(int index, const std::string &name, double x, double y);
    void addEdge(int from, int to, double distance, double fuelCost, double timeCost);

    int getNumCities() const;
    std::string getCityName(int index) const;
    const std::vector<Edge>& getNeighbors(int city) const;
    std::pair<double,double> getCityCoords(int index) const;
};

#endif
