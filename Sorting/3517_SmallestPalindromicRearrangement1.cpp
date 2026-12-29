class Solution {
public:
    string smallestPalindrome(string s) {
        map<char, int> map_char_counts = {
            {'a', 0}, {'b', 0}, {'c', 0}, {'d', 0}, {'e', 0}, {'f', 0},
            {'g', 0}, {'h', 0}, {'i', 0}, {'j', 0}, {'k', 0}, {'l', 0},
            {'m', 0}, {'n', 0}, {'o', 0}, {'p', 0}, {'q', 0}, {'r', 0},
            {'s', 0}, {'t', 0}, {'u', 0}, {'v', 0}, {'w', 0}, {'x', 0},
            {'y', 0}, {'z', 0}
        };

        //! A palindrome with odd number of characters will have one lone char in the center
        char loneCharacter = ' ';
        if (s.size() % 2 == 1)
            loneCharacter = s[s.size() / 2];

        //! Take counts of each character occurrence
        for (int i=0; i < s.size(); i++) {
            map_char_counts[s[i]]++;
        }

        string result = "";
        //! Forward - front half
        for (auto it = map_char_counts.begin(); it != map_char_counts.end(); ++it) {
            int count = it->second / 2; //! half of the count in front half
            while (count > 0) {
                result += it->first; count --;
            }
        }

        //! Insert our center character if input is odd length
        if (loneCharacter != ' ') 
            result += loneCharacter;

        //! Inverted - back half
        for (auto it = map_char_counts.rbegin(); it != map_char_counts.rend(); ++it) {
            int count = (it->second / 2); //! half of the count in back half
            while (count > 0 ) {
                result += it->first; count --;
            }
        }

        return result;
    }
};
