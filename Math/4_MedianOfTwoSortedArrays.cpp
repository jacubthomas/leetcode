class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        //! Assuming our dataset has an odd number of elements, the median should be directly sorted middle
        int medianLeftIndex = (nums1.size() + nums2.size()) / 2;
        int medianRightIndex = medianLeftIndex;
        //! Medians on datasets with even number of elements requiring averaging the two-most center elements
        if ((nums1.size() + nums2.size()) % 2 == 0) 
            medianRightIndex++;

        return mergeSortedMedian(nums1, nums2, medianLeftIndex, medianRightIndex);
    }

    //! Intuitive Merge-Sort - O(m + n)
    //! Unfortunately, this problem restricts solutions down to O(log(m + n))
    double mergeSortedMedian(const vector<int>& nums1, const vector<int>& nums2, const int medianLeftIndex, const int medianRightIndex) {
        //! Index for current element in each of arrays
        int left = 0; int right = 0;
        //! We will track last two picked elements to simplify our calculation in the end
        //! This also reduces the memory footprint, by not unnecessarily storing all picked elements = we only care about the median
        vector<int> lastPicked(2, 0);
        int lastPickedIndex = 0;
        //! We can stop when we've arrived at our precalculated median index
        while (left + right <= medianLeftIndex) {
            lastPickedIndex = (left + right) % 2;
            //! We cannot go left anymore
            if (left == nums1.size()) {
                lastPicked[lastPickedIndex] = nums2[right];
                right++;
                continue;
            }
            //! We cannot go right anymore
            else if (right == nums2.size()) {
                lastPicked[lastPickedIndex] = nums1[left];
                left++; 
                continue;
            }
            //! We're free either way, choose the lesser num
            const int numLeft = nums1[left];
            const int numRight = nums2[right];
            if (numLeft <= numRight) {
                lastPicked[lastPickedIndex] = nums1[left];
                left++; 
            } else { 
                lastPicked[lastPickedIndex] = nums2[right];
                right++;
            }
        }
        
        //! Odd number of elements result in an exact existing median
        if (medianLeftIndex == medianRightIndex) {
            return lastPicked[lastPickedIndex];
        //! Even number of elements results in a median from averaged existing middle values
        } else {
                return (lastPicked[0] + lastPicked[1]) / 2.0;
        } 
    }
};
