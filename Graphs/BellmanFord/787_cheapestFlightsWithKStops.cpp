/*! 
 * Modified Bellman-Ford algorithm
 * Instead (# of Nodes - 1) iterations, we do (# of stops + 1)
 * Where typical BF algorithm will update shortest distance immediately upon discovery, we will write them to a snapshot of the current iteration.
 * In this way, we can ensure each iteration finds the shortest path for the current number of stops.
 * i = 0, only non-stop flights
 * i = 1, shortest path for one-stop flights
 * .........................................
 * i = k, shortest path for k-stop flights
 */
class Solution {
public:
    bool hasEstablishedPath(const int node) 
    {
        return node != numeric_limits<int>::max();
    }
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        if (k < 0) return -1;

        vector<int> previousList; //! Snapshot
        vector<int> currentList;
        for (int i=0; i < n; i++)
        { 
            currentList.push_back(numeric_limits<int>::max()); 
            previousList.push_back(numeric_limits<int>::max()); 
        }
        currentList[src] = 0;
        previousList[src] = 0;

        /*!
         * We don't count the final destination as a stop
         * LA -> NY is 0 stops
         * LA -> TX -> NY is 1 stop
         */
        for (int i=0; i < k+1; i++)
        {
            //! Bellman-Ford considers all edges
            for (vector<int> flight: flights)
            {
                //! Read from last iteration so we only improve 1 hop per iteration
                //! Typical Bellman-Ford can find the shortest path faster than we want
                const int src = previousList[flight[0]];
                const int dest = currentList[flight[1]];
                const int price = flight[2];

                if (hasEstablishedPath(src) == false) continue;

                //! Update if path improves
                const int newPrice = src + price;
                if (newPrice < dest)
                   currentList[flight[1]] = newPrice;
            }

            //! Update our snapshot for the path improvements discovered on this iteration
            for (int j=0; j < n; j++) 
                previousList[j] = currentList[j];
        }
      
        return currentList[dst] == numeric_limits<int>::max() 
            ? -1 
            : currentList[dst];
    }
};
