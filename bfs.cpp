
#include "bfs.h"
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

void runBFS(Graph &g, int start, int end) {
    int n = g.getNumCities();
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    while(!q.empty()){
        int u = q.front(); q.pop();
        if(u == end) break;

        for(auto &edge : g.getNeighbors(u)){
            if(!visited[edge.to]){
                visited[edge.to] = true;
                parent[edge.to] = u;
                q.push(edge.to);
            }
        }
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

    if(path.back() != start){
        cout<<"\nNo path found via BFS\n\n";
        return;
    }

    reverse(path.begin(), path.end());
    cout<<"\nBFS Path: ";
    for(size_t i=0;i<path.size();i++){
        cout<<g.getCityName(path[i]);
        if(i!=path.size()-1) cout<<" -> ";
    }
    cout<<"\nTotal Distance: "<<totalDistance
        <<", Fuel: "<<totalFuel
        <<", Time: "<<totalTime<<"\n\n";
}
