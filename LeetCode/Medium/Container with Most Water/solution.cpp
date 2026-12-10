class Solution {
public:
    int maxArea(vector<int>& height) {
        int maxArea = 0;
        int left = 0;
        int right = height.size() - 1;

        while (left < right) {
            // Calculate current container volume
            maxArea = max(maxArea, (right - left) * min(height[left], height[right]));

            // Always ditch the shorter wall!
            if (height[left] < height[right]) {
                left++;
            } else {
                right--;
            }
        }

        return maxArea;
    }
};