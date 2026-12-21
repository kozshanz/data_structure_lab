#ifndef MAX_HEAP_HPP
#define MAX_HEAP_HPP

#include "DynamicArray.hpp"
#include "HashMap.hpp"
#include <stdexcept>

/**
 * Binary Max-Heap keyed by HashtagEntry::frequency (tie-broken alphabetically by tag).
 * Supports O(m) Floyd's heap construction and O(m + K log m) Top-K extraction.
 */
class MaxHeap {
private:
    DynamicArray<HashtagEntry> heap_;

    bool hasHigherPriority(const HashtagEntry& a, const HashtagEntry& b) const {
        if (a.frequency != b.frequency) {
            return a.frequency > b.frequency;
        }
        return a.tag < b.tag;
    }

    void swapEntries(int i, int j) {
        HashtagEntry tmp = heap_[i];
        heap_[i] = heap_[j];
        heap_[j] = tmp;
    }

    void siftUp(int idx, long long* opCount = nullptr) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (opCount) ++(*opCount);
            if (hasHigherPriority(heap_[idx], heap_[parent])) {
                swapEntries(idx, parent);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx, long long* opCount = nullptr) {
        int n = heap_.size();
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int largest = idx;

            if (left < n) {
                if (opCount) ++(*opCount);
                if (hasHigherPriority(heap_[left], heap_[largest])) {
                    largest = left;
                }
            }
            if (right < n) {
                if (opCount) ++(*opCount);
                if (hasHigherPriority(heap_[right], heap_[largest])) {
                    largest = right;
                }
            }
            if (largest != idx) {
                swapEntries(idx, largest);
                idx = largest;
            } else {
                break;
            }
        }
    }

public:
    MaxHeap() {}

    /**
     * Builds Max-Heap from an array of entries in O(m) time.
     */
    void buildHeap(const DynamicArray<HashtagEntry>& entries, long long* opCount = nullptr) {
        heap_ = entries;
        for (int i = (heap_.size() / 2) - 1; i >= 0; --i) {
            siftDown(i, opCount);
        }
    }

    void insert(const HashtagEntry& entry, long long* opCount = nullptr) {
        heap_.push_back(entry);
        siftUp(heap_.size() - 1, opCount);
    }

    const HashtagEntry& peek() const {
        if (heap_.empty()) {
            throw std::runtime_error("MaxHeap underflow: cannot peek an empty heap.");
        }
        return heap_[0];
    }

    HashtagEntry extractMax(long long* opCount = nullptr) {
        if (heap_.empty()) {
            throw std::runtime_error("MaxHeap underflow: cannot extractMax from an empty heap.");
        }
        HashtagEntry top = heap_[0];
        heap_[0] = heap_[heap_.size() - 1];
        heap_.pop_back();
        if (!heap_.empty()) {
            siftDown(0, opCount);
        }
        return top;
    }

    bool isEmpty() const { return heap_.empty(); }
    int size() const { return heap_.size(); }
    void clear() { heap_.clear(); }
};

#endif // MAX_HEAP_HPP
