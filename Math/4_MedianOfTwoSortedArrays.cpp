class Solution {
public:
    //! SOLUTION 2 - Binary Search O(log(min(m,n))) ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        //! `Better Performance`: searching the smaller array
        //! `Simpler Boundary Handling`: ensures the second partition index stays within bounds (b_slots = left_partition_slots - a_slots)
        if (nums1.size() > nums2.size())
            return findMedianSortedArrays(nums2, nums1);

        const int combinedSize = nums1.size() + nums2.size();
        //! Ensures our `anchor` median index is always contained in the left partitioned arrays
        const int leftPartitionSize = (combinedSize + 1)/ 2;

        //! There are M+1 possible cuts for an M-sized array (no elements, some elements, all elements)
        int left_1 = 0; int right_1 = nums1.size();

        while (true) {
            //! Calculate the split points
            const int mid_1 = left_1 + ((right_1 - left_1) / 2);
            const int mid_2 = leftPartitionSize - mid_1;
            //! We must ensure the largest elements in the left partition, are not larger than the smallest in the right
            //! Otherwise, the median is not captured in our left
            //! Also, handle all edge cases - it is entirely possible one array feeds an entire partition
            const int smallestElementInRight_1 = (mid_1 < nums1.size()) ? nums1[mid_1] : numeric_limits<int>::max();
            const int smallestElementInRight_2 = (mid_2 < nums2.size()) ? nums2[mid_2] : numeric_limits<int>::max();
            const int largestElementInLeft_1 = (mid_1 - 1 > -1) ? nums1[mid_1 - 1] : numeric_limits<int>::min();
            const int largestElementInLeft_2 = (mid_2 - 1 > -1) ? nums2[mid_2 - 1] : numeric_limits<int>::min();

            //! Check 1: ensure nums_1 left IS NOT larger than nums_2 right
            if (largestElementInLeft_1 > smallestElementInRight_2) {
                //! No, so shrink nums_1 left smaller
                right_1 = mid_1 - 1; continue;
            }

            //! Check 2: ensure nums_2 left IS NOT larger than nums_1 right
            if (largestElementInLeft_2 > smallestElementInRight_1) {
                //! No, so grow nums_1 left
                left_1 = mid_1 + 1; continue;
            }     

            //! Odd number of elements 
            //! Median is largest value present in the left partitions
            if (combinedSize % 2 == 1) 
                return max(largestElementInLeft_1, largestElementInLeft_2);
            //! Even number of elements
            //! Median is the average of largest left + smallest right
            else
                return (max(largestElementInLeft_1, largestElementInLeft_2) + min(smallestElementInRight_1, smallestElementInRight_2)) / 2.0;
        }
     }

    /*! SOLUTION 1 - Merge Sort O(m+n) ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
            //! Assuming our dataset has an odd number of elements, the median should be directly sorted middle
            int medianLeftIndex = (nums1.size() + nums2.size()) / 2;
            int medianRightIndex = medianLeftIndex;
            //! Medians on datasets with even number of elements requiring averaging the two-most center elements
            if ((nums1.size() + nums2.size()) % 2 == 0) 
                medianRightIndex++;

            return mergeSortedMedian(nums1, nums2, medianLeftIndex, medianRightIndex);
        }
    */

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
