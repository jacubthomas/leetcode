class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        //! Problem setup
        vector<vector<int>> result;
        vector<int> combo;
        vector<int> nums(n);
        for (int i=0; i < n; i++) 
            nums[i] = i+1;
        //! Pass setup to our core algorithm
        dfsBacktrack(nums, 0, combo, k, result);
        return result;
    }

    void dfsBacktrack(const vector<int>& nums, 
                      const int startIndex, 
                      vector<int>& combo, 
                      const int k, 
                      vector<vector<int>>& result) {
        //! Base case - discovered another combination
        if (combo.size() == k) {
            result.push_back(combo);
            return;
        }

        //! Build upon current combination by considering all subsequent elements
        //! One at a time and backtracking after each
        for (int i=startIndex; i < nums.size(); i++) {
            combo.push_back(nums[i]);
            dfsBacktrack(nums, i+1, combo, k, result);
            combo.pop_back();
        }
    }
};
