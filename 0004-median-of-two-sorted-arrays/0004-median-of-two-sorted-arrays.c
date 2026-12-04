#include <limits.h>

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    // 1. Always search the smaller array
    if (nums1Size > nums2Size) {
        return findMedianSortedArrays(nums2, nums2Size, nums1, nums1Size);
    }

    int m = nums1Size, n = nums2Size;
    int low = 0, high = m;
    int half = (m + n + 1) / 2;

    while (low <= high) {
        int i = (low + high) / 2; // Cut in nums1
        int j = half - i;         // Cut in nums2

        // 4 numbers bordering the cuts (use INT_MIN / INT_MAX at array edges)
        int left1  = (i == 0) ? INT_MIN : nums1[i - 1];
        int right1 = (i == m) ? INT_MAX : nums1[i];
        int left2  = (j == 0) ? INT_MIN : nums2[j - 1];
        int right2 = (j == n) ? INT_MAX : nums2[j];

        // Valid cut found
        if (left1 <= right2 && left2 <= right1) {
            int maxLeft = (left1 > left2) ? left1 : left2;
            if ((m + n) % 2 == 1) return maxLeft;

            int minRight = (right1 < right2) ? right1 : right2;
            return (maxLeft + minRight) / 2.0;
        }

        // Slide the cut in nums1 left or right
        if (left1 > right2) {
            high = i - 1;
        } else {
            low = i + 1;
        }
    }

    return 0.0;
}