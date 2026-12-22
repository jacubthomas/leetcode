class Solution {
public:
  int minSubArrayLen(int target, vector<int>& nums) {
     
      //! Trivial case - any 1 element that equals target is the smallest possible subarray
      for(int num: nums)
          if (num == target) 
              return 1;
  
      int minSubArray = numeric_limits<int>::max();
      
      //! Sliding Window Approach
      int i=0; int j=0; int sum=0;
      while (i <= j && j < nums.size()) {
          //! Grow the window
          if (sum < target)
              sum += nums[j++];
        
          //! Shrink the window back down and reevaluate min as we do
          while (sum >= target) {
              minSubArray = min(minSubArray, j - i);
              sum -= nums[i++];
          }
      }
  
      //! Return 0 if we didn't find any subarrays that sum to at least target
      return minSubArray == numeric_limits<int>::max() ? 0 : minSubArray;
  }
};
