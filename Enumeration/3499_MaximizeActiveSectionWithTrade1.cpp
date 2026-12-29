struct Block {
    int count;
    bool isOne;

    Block(const int count, const bool isOne) {
        this->count = count;
        this->isOne = isOne;
    }
};

class Solution {
public:
    int maxActiveSectionsAfterTrade(string s) {
        //! trivial cases
        if (s.size() == 1) return s[0] == '0' ? 0 : 1;

        //! Count how many active sessions are already present
        int baselineProfits = count(s.cbegin(), s.cend(), '1');

        // It's easier to work with precounted contiguous blocks
        vector<Block> sums;
        sums.push_back(Block(0, true)); //! Sandwich with ones that don't contribute to sums
        sums.push_back(Block(1, s[0] == '1'));
        for (int i=1; i < s.size(); i++) {
            if (s[i] == s[i-1]) {
                sums[sums.size()-1].count++;
            } else {
                sums.push_back(Block(1, s[i] == '1'));
            }
        }
        sums.push_back(Block(0, true)); //! Sandwich with ones that don't contribute to sums
        
        //! Step through summed contiguous areas
        //! Look for candidates matching pattern 0 ... 1 ... 0
        int index = 0; int maxProfit = 0;
        while (index < sums.size()) {
            Block current_block = sums[index];
            if (current_block.isOne == false ||
                index-1 < 0 || index+1 >= sums.size()) { //! Legal candidates cannot be on the very edge
                index++; continue;
            }
            if (sums[index-1].isOne || sums[index+1].isOne) { //! Legal candidates must be sandwiched by 0s
                index++; continue;
            }

            //! Count how many 0s we flip here and update max profit if we hit a new high
            const int sum = sums[index-1].count + sums[index+1].count;
            maxProfit = max(maxProfit, sum);
            index++;
        }

        //! Money already in the bank + biggest trade
        return baselineProfits + maxProfit;
    }
};



