class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        dfsBacktrack(nums, 0, vector<int>(), result);
        return result;
    }

    void dfsBacktrack(const vector<int>& nums, const int startIndex, vector<int> path, vector<vector<int>>& result) {
        //! No remaining elements to consider
        //! The current path is now a complete subset
        if (startIndex == nums.size()) {
            result.push_back(path);
            return;
        }

        //! Recursively explore each remaining element as the next selection
        //! `i+1` ensures we only consider subsequent elements, preventing duplicates and maintaining ordering
        for (int i=startIndex; i < nums.size(); i++) {
            path.push_back(nums[i]);
            dfsBacktrack(nums, i+1, path, result);
            path.pop_back();
        }

        //! Choose nothing more - `trickiest part`
        //! The current path is also a complete, valid subset
        result.push_back(path);
    }
};
