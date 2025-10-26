#include "dijkstra.h"
#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

void runDijkstra(Graph &g, int start, int end, int metric){
    int n = g.getNumCities();
    vector<double> cost(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);

    typedef pair<double,int> P;
    priority_queue<P, vector<P>, greater<P>> pq;

    cost[start] = 0;
    pq.push(P(0, start));

    while(!pq.empty()){
        P top = pq.top(); pq.pop();
        int u = top.second;

        if(u == end) break;

        for(auto &edge : g.getNeighbors(u)){
            double edgeCost;
            if(metric == 1) edgeCost = edge.distance;
            else if(metric == 2) edgeCost = edge.fuelCost;
            else edgeCost = edge.timeCost;

            if(cost[u] + edgeCost < cost[edge.to]){
                cost[edge.to] = cost[u] + edgeCost;
                parent[edge.to] = u;
                pq.push(P(cost[edge.to], edge.to));
            }
        }
    }

    vector<int> path;
    int node = end;
    double totalDistance=0, totalFuel=0, totalTime=0;

    while(node != -1){
        path.push_back(node);
        if(parent[node] != -1){
            for(auto &edge : g.getNeighbors(parent[node])){
                if(edge.to == node){
                    totalDistance += edge.distance;
                    totalFuel += edge.fuelCost;
                    totalTime += edge.timeCost;
                    break;
                }
            }
        }
        node = parent[node];
    }

    if(path.back() != start){
        cout<<"\nNo path found via Dijkstra\n\n";
        return;
    }

    reverse(path.begin(), path.end());
    cout<<"\nDijkstra Path: ";
    for(size_t i=0;i<path.size();i++){
        cout<<g.getCityName(path[i]);
        if(i != path.size()-1) cout<<" -> ";
    }
    cout<<"\nTotal Distance: "<<totalDistance
        <<", Fuel: "<<totalFuel
        <<", Time: "<<totalTime<<"\n\n";
}
