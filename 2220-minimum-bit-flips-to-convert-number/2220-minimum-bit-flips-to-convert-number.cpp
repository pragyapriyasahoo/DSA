class Solution {
public:
    int minBitFlips(int start, int goal) {
        int x = start ^ goal;
        int flips = 0;
        while (x > 0) {
            flips += (x & 1);
            x >>= 1;
        }
        return flips;
    }
};