class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int buy1 = prices[0];
        int buy2 = prices[0];
        int profit1 = 0;
        int profit2 = 0;

        for (int price:prices){
            buy1 = min(buy1,price);
            profit1 = max(profit1,price - buy1);

            buy2 = min(buy2,price - profit1);
            profit2 = max(profit2,price - buy2);
        }
        return profit2;
    }
};