/*!
  Q3. Largest Rectangle in Histogram - `Hard`
  
  Given an array of integers heights representing the histogram's bar height where the width of each bar is 1, return the area of the largest rectangle in the histogram.
  
  Example 1:
  Input: heights = [2,1,5,6,2,3]
  Output: 10
  Explanation: The above is a histogram where width of each bar is 1.
  The largest rectangle is shown in the red area, which has an area = 10 units.
  
  Example 2:
  Input: heights = [2,4]
  Output: 4
   
  Constraints:
  1 <= heights.length <= 105
  0 <= heights[i] <= 104
 */
#include <algorithm>
#include <cmath>
#include <stack>
#include <vector>

using namespace std;

class Solution {
public:

    void drainStack(vector<int>& heights, stack<int>& mStack, int i, int& maxArea)
    {
        while (mStack.empty() == false && 
               (i == heights.size() || heights[i] < heights[mStack.top()]))
        {
            int height = heights[mStack.top()]; mStack.pop();
            int width = i - 1;
            if (mStack.empty() == false) width -= mStack.top();
            else width -= -1;
            maxArea = max(maxArea, width * height);
        }
    }

    int largestRectangleArea(vector<int>& heights) {
        int maxArea = 0;
        stack<int> mStack;
        
        int i = 0;
        while (i < heights.size()) {
            //! Resets
            if (heights[i] == 0) {
                drainStack(heights, mStack, i, maxArea);
                mStack.push(i);
                i++; continue;
            }

            //! Nothing to do
            if (mStack.empty()) {
                mStack.push(i); i++; continue;
            }

            if (heights[i] < heights[mStack.top()]) {
                drainStack(heights, mStack, i, maxArea);
                mStack.push(i); i++; continue;
            }

            //! Grow the stack
            mStack.push(i); i++;
        }

        //! Drain stack for one last evaluation
        drainStack(heights, mStack, i, maxArea);

        return maxArea;
    }
};
