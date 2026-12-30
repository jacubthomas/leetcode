class Solution {
public:
    bool isPowerOfTwo(int n) {
        if (n <= 0) return false;
        return Solution5(n);
    }

    bool Solution1(int n) {
        while (n > 1) {
            if (n % 2 == 1) return false;
            n /= 2;
        }
        return (n == 0 || n == 1);
    }

    bool Solution2(unsigned int n) {
        int sumBits = 0;
        for (int i=0; i < 8 && sumBits < 2; i++)
            for (int j=0; j < 4; j++, n >>= 1)
                sumBits += n & 1;
        return sumBits == 1;
    }

    bool Solution3(int n) {
        set<int> setPowers = { 
            1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824 
        };
        return setPowers.find(n) != setPowers.end();
    }

    /*!
     * Using `2's Complement to isolate` the rightmost, least-significant bit
     * `Powers of 2 will only have 1 bit set`
     * `When we isolate the rightmost bit and compare, only powers of 2 will not change in value`
     * All other numbers will lose a bit in this process and change in value
     * `(-n) = (~n + 1)` 
     */
    bool Solution4(int n) {
        return (n & (~n + 1)) == n; 
    }

    /*!
     * `Powers of 2 will only have 1 bit set`
     * If we `turn off the rightmost, least-significant bit` and the value is greater than 0
     * We have `determined there were at least 2 bits set on`
     * `Thereby, it is not a power of 2`
     * Note that there is one possible negative value with only 1 bit set on, but no power of 2 is negative
     */
    bool Solution5(int n) {
        return (n & (n-1)) == 0;
    }
};
