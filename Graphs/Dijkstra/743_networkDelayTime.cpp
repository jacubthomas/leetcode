#include <limits>
#include <queue>
#include <utility> //! std::pair
// using namespace std; 

//! Convenenience struct for readability
struct Edge{
    public:
        int destination;
        int weight;

        Edge(pair<int,int> e)
        {
            this->destination = e.first;
            this->weight = e.second;
        }
};

//! Convenenience struct for readability
struct Node {
    public:
        int vertex;
        vector<struct Edge> edges;
        int distanceFromK;

        Node(int vertex)
        {
            this->vertex = vertex;
            this->distanceFromK = numeric_limits<int>::max();
        }
};

//! Solving with adaption to dijkstra's shortest path algorithm
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) 
    {
        //! Trivial case
        if (n == 1) return 0;

        //! Convenience
        k--;

        //! Establish our base for the graph, Nodes [1,n]
        vector<Node*> vecNodes;
        for (int i=0; i < n; i++)
            vecNodes.push_back(new Node(i+1));
        //! Node `k` has no distance from itself
        vecNodes[k]->distanceFromK = 0;

        /*!
         * Establish our priority_queue so we can run dijkstra's
         * (distance, node)
         * Min-heap uses a > b
         */
        auto comp = [](const pair<int,int>& a, const pair<int,int>& b) {
            if (a.first != b.first) return a.first > b.first;
            else return a.second > b.second;
        };
        priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(comp)> pq(comp);

        //! Now complete our graph representation by connecting each Node's edges to other Nodes
        for (vector<int> time: times)
        {
            Node* node = vecNodes[time[0]-1];
            int destination = time[1]-1; int weight = time[2];
            node->edges.push_back(
                Edge(make_pair(destination, weight))
            );
        }

        //! Start by pushing all Node `k`'s edges onto the queue
        for (Edge edge: vecNodes[k]->edges)
            pq.push(make_pair(edge.weight, edge.destination));

        int numNodesExplored = 1;
        while (pq.empty() == false && numNodesExplored < n)
        {
            pair<int,int> edge = pq.top();
            pq.pop();

            Node* currentNode = vecNodes[edge.second];
            if (edge.first >= currentNode->distanceFromK) continue;

            currentNode->distanceFromK = edge.first;
            numNodesExplored++;

            for (Edge neighbor: currentNode->edges)
                pq.push(make_pair(currentNode->distanceFromK + neighbor.weight, neighbor.destination));
        }

        /*! 
         * Find our final result
         * Max distance from k will provide the minimum time for all nodes to be informed
         */
        int result = -1;
        if (numNodesExplored  == n)
            for (Node* node: vecNodes)
                result = max(result, node->distanceFromK);

        return result;
    }
};
