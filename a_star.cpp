#include "a_star.h"
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <limits>
#include <algorithm>
using namespace std;

struct AStarNode{
    int city;
    double gCost;
    double fCost;
    bool operator>(const AStarNode &other) const { return fCost > other.fCost; }
};

double heuristic(Graph &g, int a, int b){
    pair<double,double> coordA = g.getCityCoords(a);
    pair<double,double> coordB = g.getCityCoords(b);
    double x1 = coordA.first;
    double y1 = coordA.second;
    double x2 = coordB.first;
    double y2 = coordB.second;
    return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
}

void runAStar(Graph &g, int start, int end, int metric){
    int n = g.getNumCities();
    vector<double> gCost(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);

    priority_queue<AStarNode, vector<AStarNode>, greater<AStarNode>> pq;

    gCost[start] = 0;
    AStarNode startNode = {start, 0, heuristic(g,start,end)};
    pq.push(startNode);

    while(!pq.empty()){
        AStarNode current = pq.top(); pq.pop();
        int u = current.city;

        if(u == end) break;

        for(auto &edge : g.getNeighbors(u)){
            double edgeCost;
            if(metric == 1) edgeCost = edge.distance;
            else if(metric == 2) edgeCost = edge.fuelCost;
            else edgeCost = edge.timeCost;

            if(gCost[u] + edgeCost < gCost[edge.to]){
                gCost[edge.to] = gCost[u] + edgeCost;
                parent[edge.to] = u;
                AStarNode nextNode = {edge.to, gCost[edge.to], gCost[edge.to]+heuristic(g, edge.to, end)};
                pq.push(nextNode);
            }
        }
    }

    vector<int> path;
    int node = end;
    double totalDistance=0, totalFuel=0, totalTime=0;

    while(node != -1){
        path.push_back(node);
        if(parent[node]!=-1){
            for(auto &edge : g.getNeighbors(parent[node])){
                if(edge.to==node){
                    totalDistance += edge.distance;
                    totalFuel += edge.fuelCost;
                    totalTime += edge.timeCost;
                    break;
                }
            }
        }
        node = parent[node];
    }

    if(path.back()!=start){
        cout<<"\nNo path found via A*\n\n";
        return;
    }

    reverse(path.begin(), path.end());
    cout<<"\nA* Path: ";
    for(size_t i=0;i<path.size();i++){
        cout<<g.getCityName(path[i]);
        if(i!=path.size()-1) cout<<" -> ";
    }
    cout<<"\nTotal Distance: "<<totalDistance
        <<", Fuel: "<<totalFuel
        <<", Time: "<<totalTime<<"\n\n";
}

