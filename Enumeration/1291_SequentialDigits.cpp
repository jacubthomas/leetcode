class Solution {
public:
    //! Predefine our base sequential numbers for the potential range number of digits
    const vector<int> baseForNumDigits = {
        12,
        123,
        1234,
        12345,
        123456,
        1234567,
        12345678,
        123456789
    };

    //! Incrementing for number of digits from our base
    const vector<int> maskForNumDigits = {
        11,
        111,
        1111,
        11111,
        111111,
        1111111,
        11111111,
        111111111
    };

    //! Helper to get our starting number of digits - `low`
    int getNumDigits(int number) {
        int digits = 1;
        while (number > 9) {
            digits++;
            number /= 10;
        }
        return digits;
    }

    vector<int> sequentialDigits(int low, int high) {

        //! Gather all sequential numbers for smallest num digits to largest
        vector<int> all_sequential_digits;
        int current_num_digits = getNumDigits(low);
        int current_num = baseForNumDigits[current_num_digits - 2];
        
        while (current_num <= high) { //! break early when we've exceeded high
            all_sequential_digits.push_back(current_num);
            const int next_num = current_num + maskForNumDigits[current_num_digits - 2];
            if (next_num % 10 != 0) { //! still producing valid sequential nums
                current_num = next_num;
            } else { //! wrapping around to +1 number of digits, handle
                current_num_digits++;
                if (current_num_digits - 2 >= maskForNumDigits.size()) break;
                current_num = baseForNumDigits[current_num_digits - 2];
            }
        }

        //! Distill all gathered into range [low, high]
        vector<int> result;
        for (int i = 0; i < all_sequential_digits.size(); i++) 
            if (all_sequential_digits[i] >= low && all_sequential_digits[i] <= high) 
                result.push_back(all_sequential_digits[i]);
        
        return result;
    }
};
