#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include "DynamicArray.hpp"
#include "Post.hpp"

enum class SortCriteria {
    TIMESTAMP_DESC,
    TIMESTAMP_ASC,
    ENGAGEMENT_DESC,
    ENGAGEMENT_ASC
};

namespace detail {

inline bool comparePosts(const Post& a, const Post& b, SortCriteria criteria) {
    switch (criteria) {
        case SortCriteria::TIMESTAMP_DESC:
            if (a.timestamp != b.timestamp) return a.timestamp > b.timestamp;
            return a.id > b.id;
        case SortCriteria::TIMESTAMP_ASC:
            if (a.timestamp != b.timestamp) return a.timestamp < b.timestamp;
            return a.id < b.id;
        case SortCriteria::ENGAGEMENT_DESC:
            if (a.engagement != b.engagement) return a.engagement > b.engagement;
            return a.timestamp > b.timestamp;
        case SortCriteria::ENGAGEMENT_ASC:
            if (a.engagement != b.engagement) return a.engagement < b.engagement;
            return a.timestamp < b.timestamp;
    }
    return a.id < b.id;
}

inline void mergeRange(DynamicArray<Post>& arr,
                       DynamicArray<Post>& temp,
                       int left,
                       int mid,
                       int right,
                       SortCriteria criteria,
                       long long* opCount) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (opCount) ++(*opCount);
        if (comparePosts(arr[i], arr[j], criteria)) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int idx = left; idx <= right; ++idx) {
        arr[idx] = temp[idx];
    }
}

inline void mergeSortRecursive(DynamicArray<Post>& arr,
                               DynamicArray<Post>& temp,
                               int left,
                               int right,
                               SortCriteria criteria,
                               long long* opCount) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortRecursive(arr, temp, left, mid, criteria, opCount);
    mergeSortRecursive(arr, temp, mid + 1, right, criteria, opCount);
    mergeRange(arr, temp, left, mid, right, criteria, opCount);
}

} // namespace detail

/**
 * Custom Merge Sort in O(n log n) time (replaces std::sort).
 */
inline void mergeSortPosts(DynamicArray<Post>& arr, SortCriteria criteria, long long* opCount = nullptr) {
    if (arr.size() <= 1) {
        return;
    }
    DynamicArray<Post> temp(arr.size());
    for (int i = 0; i < arr.size(); ++i) {
        temp.push_back(arr[i]);
    }
    detail::mergeSortRecursive(arr, temp, 0, arr.size() - 1, criteria, opCount);
}

#endif // MERGE_SORT_HPP
