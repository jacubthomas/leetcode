class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        return binarySearch(nums, target, 0, nums.size());
    }

    int binarySearch(const vector<int>& nums, const int target, const int left, const int right) {
        /*! 
         * We didn't find the target value, but we found the index where it should be!
         * This is because we shrink the problem space by half each call
         * When there is only one possible index left, that's the only place target can be placed maintaining order
         */
        if (left == right) return left;
        //! Midpoint is base (left) + half the distance across
        int mid = left + ((right - left) / 2);
        //! We found our target value, return its index
        if (nums[mid] == target) 
            return mid;
        //! We're above the target, chop the top half of the search space    
        else if (nums[mid] > target)
            return binarySearch(nums, target, left, mid);
        //! We're below the target, chop the bottom half of the search space
        else
            return binarySearch(nums, target, mid+1, right);
    }
};
