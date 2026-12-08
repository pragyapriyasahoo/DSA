class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int sold = 0;
        int held = INT_MIN;
        int reset = 0;

        for (int price : prices) {
            int preSold = sold;
            sold = held + price;
            held = max(held, reset - price);
            reset = max(reset, preSold);
        }

        return max(sold, reset);
        
    }
};