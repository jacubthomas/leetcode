class Solution {
public:
    long long sumAndMultiply(int n) {
        long long result = 0;
        int digitSum = 0;
        const string strNum = to_string(n);
        for (int i=0; i < strNum.size(); i++) {
            if (strNum[i] != '0') {
                //! Capture the current digit - translate from char to int
                const int digit = strNum[i] - '0';
                result *= 10;               //! Slide existing values left by 1
                result += digit;            //! Include newest digit
                digitSum += digit;          //! Add newest digit to running sum
            }
        }
        //! Finalize answer with last calculation
        result *= digitSum;
        return result;
    }
};
