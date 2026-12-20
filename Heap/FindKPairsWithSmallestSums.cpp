/*!
Q2. Find K Pairs with Smallest Sums - `Medium`

You are given two integer arrays nums1 and nums2 sorted in non-decreasing order and an integer k.
Define a pair (u, v) which consists of one element from the first array and one element from the second array.
Return the k pairs (u1, v1), (u2, v2), ..., (uk, vk) with the smallest sums.

Example 1:
Input:
vector<int> nums1 = {1, 7, 11};
vector<int> nums2 = {2, 4, 6};
int k = 3;
Output: [[1,2],[1,4],[1,6]]
Explanation: The first 3 pairs are returned from the sequence: [1,2],[1,4],[1,6],[7,2],[7,4],[11,2],[7,6],[11,4],[11,6]

Example 2:
Input:
vector<int> nums1 = {1, 1, 2};
vector<int> nums2 = {1, 2, 3};
int k = 2;
Output: [[1,1],[1,1]]
Explanation: The first 2 pairs are returned from the sequence: [1,1],[1,1],[1,2],[2,1],[1,2],[2,2],[1,3],[1,3],[2,3]
 

Constraints:
1 <= nums1.length, nums2.length <= 105
-109 <= nums1[i], nums2[i] <= 109
nums1 and nums2 both are sorted in non-decreasing order.
1 <= k <= 104
k <= nums1.length * nums2.length
*/
#include<queue>

class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) { 
        return maxHeapSolution(nums1, nums2, k);
    }

    vector<vector<int>> maxHeapSolution(vector<int>& nums1, vector<int>& nums2, int k) { 
        //! Setup up our results with preallocated memory
        //! More performant if we know exactly how many results we will end up with
        vector<vector<int>> result(k, vector<int>(2, 0));

        /*! 
         * Creating a max-heap
         * Useful because the largest values can easily be popped off
         * in constant time when we exceed k-pairs
         */
        auto comp = [](const vector<int>& a, const vector<int>& b) {
            return (a[0] + a[1]) < (b[0] + b[1]);
        };
        priority_queue<vector<int>, vector<vector<int>>, decltype(comp)> pq;

        //! Consider all pairs, but stop short when we can
        for (int i = 0; i < nums1.size(); i++) {
            for (int j = 0; j < nums2.size(); j++) {
                pq.push({nums1[i], nums2[j]});
                //! Too many pairs in our heap - biggest sum will pop off
                if (pq.size() > k) {
                    //! Stop short because we just popped the pair we pushed
                    //! All others to follow will be larger
                    if (pq.top()[0]  == nums1[i] && pq.top()[1] == nums2[j])
                        j = nums2.size();
                    pq.pop();
                }
            }
        }

        //! Unpack our answers in reverse order
        //! so results read smallest -> largest
        for (int i = 0; i < k; i++) {
            result[k - i - 1] = pq.top(); 
            pq.pop();
        }

        return result;
    }
};
