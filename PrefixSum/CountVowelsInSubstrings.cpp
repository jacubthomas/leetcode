/*!
  Count Vowels in Substrings - `Medium`
  
  Write a function to efficiently count vowels within specified substrings of a given string.
  The substrings will be given to you a list queries of [left, right] pairs, which correspond to the substring word[left:right + 1] in Python.
  The function should return a list of integers, where each integer represents the vowel count for the corresponding query. 
  You can assume the input string will only contain lowercase letters.
  Your function should be optimized to run efficiently for a large number of queries.
  
  Input:
  word = "prefixsum"
  queries = [[0, 2], [1, 4], [3, 5]]
  Output: [1, 2, 1]
  Explanation:
  word[0:3] -> "pre" contains 1 vowels
  word[1:5]-> "refi" contains 2 vowels
  word[3:6]-> "fix" contains 1 vowels
 */

class Solution {
public:
    bool isVowel(const char letter) {
        return (
          letter == 'a' || letter == 'e' || letter == 'i' || letter == 'o' || letter == 'u' || 
          letter == 'A' || letter == 'E' || letter == 'I' || letter == 'O' || letter == 'U'
        );
    }

    vector<int> generatePrefixSum(const string word) {
        vector<int> prefix(word.size() + 1, 0);
        for (int i=1; i <= word.size(); i++) {
            const int calc = isVowel(word[i-1]) ? 1 : 0;
            prefix[i] = prefix[i-1] + calc;
        }
        return prefix; 
    }

    vector<int> vowelStrings(string word, vector<vector<int>>& queries) {
        vector<int> results;
        vector<int> prefix = generatePrefixSum(word);

        for (const vector<int> query: queries) {
            int result = prefix[query[1]+1];
            if (query[0] > 0)
                result -= prefix[query[0]];
            results.push_back(result);
        }

        return results;
    }
};
