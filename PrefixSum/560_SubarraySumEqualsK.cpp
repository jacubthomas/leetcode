/*!
  560. Subarray Sum Equals k - `Medium`, I would say `Medium-Hard`
  
  Given an array of integers nums and an integer k, return the total number of subarrays whose sum equals to k.
  A subarray is a contiguous non-empty sequence of elements within an array. 
  
  Example 1:
  Input: nums = [1,1,1], k = 2
  Output: 2
  
  Example 2:
  Input: nums = [1,2,3], k = 3
  Output: 2
  
  Constraints:
  1 <= nums.length <= 2 * 104
  -1000 <= nums[i] <= 1000
  -107 <= k <= 107
*/

class Solution {
public:
    vector<int> generatePrefixSum(vector<int>& nums) {
        vector<int> prefix(nums.size() + 1, 0);
        for (int i=1; i <= nums.size(); i++)
            prefix[i] = prefix[i-1] + nums[i-1];
        return prefix;
    }
    
    int subarraySum(vector<int>& nums, int k) {
        int result = 0;
        vector<int> prefix = generatePrefixSum(nums);
        unordered_map<int, int> hashMap;
        /*! 
         * Represents the empty prefix before the array begins.
         * Allows us to count subarrays that start at index 0.
         */
        hashMap[0] = 1;
        for (int i=1; i < prefix.size(); i++) {
            /*!
             * `prefix[i] - target = k`
             * `prefix[i] - k = target`
             *
             * `target` is the prefix sum at an earlier position.
             * Subtracting that earlier prefix sum removes everything
             * accumulated before the beginning of our desired subarray,
             * leaving a subarray sum of k.
             */
            int target = prefix[i] - k;
            /*!
             * Count every previous occurrence of target.
             * Each occurrence represents a possible starting boundary for a subarray ending at our current position, with sum k.
             */
            if (hashMap[target] > 0) 
                result += hashMap[target];

            /*!
             * Mark every visit to this sum
             * If we encounter this prefix sum again, the elements between those two positions must sum to 0.
             * Multiple occurrences represent multiple possible starting boundaries.
             */
            hashMap[prefix[i]]++;
        }
        
        return result;
    }
};
