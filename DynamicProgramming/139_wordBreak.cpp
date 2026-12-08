//! Top-Down DP (memoization)
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) 
    {
        vector<int> memo(s.size(), -1);
        return help(s, wordDict, memo, 0, s.size());
    }
    
    bool help(string s, 
              vector<string>& wordDict, 
              vector<int>& memo, 
              int index, 
              int endIndex)
    {
        //! Beyond the scope of the word 
        if (index > endIndex) return false;

        //! We've found a working a working solution
        if (index == endIndex) return true;

        //! We've been down this path before, avoid redundant work
        if (memo[index] != -1) return memo[index];

        for (string word: wordDict)
        {
            //! Word is too big - don't waste any effort here
            if (word.size() > endIndex - index) continue;

            //! Word is a good fit + all recursive calls have words that fit what remains
            if (s.compare(index, word.size(), word) == 0 &&
                help(s, wordDict, memo, index+word.size(), endIndex) == 1
            )
            {
                memo[index] = 1;
                return true;
            }
        }

        //! We cannot find a solution if we land on this index - skip moving forward
        memo[index] = 0;
        return false;
    }
};
