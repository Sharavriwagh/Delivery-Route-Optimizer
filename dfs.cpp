#include "dfs.h"
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool dfsUtil(Graph &g, int current, int end, vector<bool> &visited, vector<int> &parent){
    visited[current] = true;
    if(current == end) return true;

    for(auto &edge : g.getNeighbors(current)){
        if(!visited[edge.to]){
            parent[edge.to] = current;
            if(dfsUtil(g, edge.to, end, visited, parent)) return true;
        }
    }
    return false;
}

void runDFS(Graph &g, int start, int end){
    int n = g.getNumCities();
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);

    if(!dfsUtil(g, start, end, visited, parent)){
        cout<<"\nNo path found via DFS\n\n";
        return;
    }

    vector<int> path;
    double totalDistance=0, totalFuel=0, totalTime=0;
    int node = end;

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

    reverse(path.begin(), path.end());
    cout<<"\nDFS Path: ";
    for(size_t i=0;i<path.size();i++){
        cout<<g.getCityName(path[i]);
        if(i!=path.size()-1) cout<<" -> ";
    }
    cout<<"\nTotal Distance: "<<totalDistance
        <<", Fuel: "<<totalFuel
        <<", Time: "<<totalTime<<"\n\n";
}
