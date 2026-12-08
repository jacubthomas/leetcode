#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <vector>

using namespace std;

struct Edge
{
    int destination;
    int weight;

    Edge(int destination, int weight)
    {
        this->destination = destination;
        this->weight = weight;
    }
};

struct Vertex
{
    int costFromSource;
    int numHops;
    vector<struct Edge> edges;

    Vertex()
    {
        this->numHops = numeric_limits<int>::max();
        this->costFromSource = numeric_limits<int>::max();
    }
};

//! Modified Dijkstra
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) 
    {

        vector<Vertex*> nodeList;
        for (int i=0; i < n; i++)
            nodeList.push_back(new Vertex());

        nodeList[src]->costFromSource = 0;

        for (vector<int> flight: flights)
        {
            const int takeoff = flight[0];
            const int land = flight[1];
            const int cost = flight[2];
            nodeList[takeoff]->edges.push_back(Edge(land, cost));
        }

        //! Min heap a > b
        auto comp = [] (const vector<int>& a, const vector<int>& b) {
            if (a[0] != b[0] ) return a[0] > b[0];
            else if (a[1] != b[1]) return a[1] > b[1];
            return a[2] > b[2];
        };

        //! Establish min-heap and push
        priority_queue<vector<int>, 
                       vector<vector<int>>,
                       decltype(comp)> pq(comp);

        for (Edge e: nodeList[src]->edges)
            pq.push({e.weight, e.destination, 1});

        map<pair<Vertex*,int>, int> best;
        while (pq.empty() == false /* || or break event */)
        {
            vector<int> edgeWithHops = pq.top();
            pq.pop();
            const int weight = edgeWithHops[0];
            Vertex* destination = nodeList[edgeWithHops[1]];
            const int hops = edgeWithHops[2];

            if (hops > k+1) continue;

            if (destination == nodeList[dst]) 
                return weight;

            pair<Vertex*, int> destWithHops = make_pair(destination, hops); 
            if (best.count(destWithHops) && best[destWithHops] <= weight) continue;

            best[destWithHops] = weight;
            for (Edge e: destWithHops.first->edges)
            {
                pq.push({weight + e.weight, e.destination, destWithHops.second + 1});
            }

        }        
        return -1;
    }
};
