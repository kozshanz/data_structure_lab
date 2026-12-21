#ifndef MIN_HEAP_HPP
#define MIN_HEAP_HPP

#include "DynamicArray.hpp"
#include "Post.hpp"
#include <stdexcept>

/**
 * Binary Min-Heap (Priority Queue) ordered by Post::timestamp (tie-broken by Post::id).
 */
class MinHeap {
private:
    DynamicArray<Post> heap_;

    bool hasHigherPriority(const Post& a, const Post& b) const {
        if (a.timestamp != b.timestamp) {
            return a.timestamp < b.timestamp;
        }
        return a.id < b.id;
    }

    void swapPosts(int i, int j) {
        Post tmp = heap_[i];
        heap_[i] = heap_[j];
        heap_[j] = tmp;
    }

    void siftUp(int idx, long long* opCount = nullptr) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (opCount) ++(*opCount);
            if (hasHigherPriority(heap_[idx], heap_[parent])) {
                swapPosts(idx, parent);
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
            int smallest = idx;

            if (left < n) {
                if (opCount) ++(*opCount);
                if (hasHigherPriority(heap_[left], heap_[smallest])) {
                    smallest = left;
                }
            }
            if (right < n) {
                if (opCount) ++(*opCount);
                if (hasHigherPriority(heap_[right], heap_[smallest])) {
                    smallest = right;
                }
            }
            if (smallest != idx) {
                swapPosts(idx, smallest);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() {}

    void insert(const Post& p, long long* opCount = nullptr) {
        heap_.push_back(p);
        siftUp(heap_.size() - 1, opCount);
    }

    const Post& peek() const {
        if (heap_.empty()) {
            throw std::runtime_error("MinHeap underflow: cannot peek an empty heap.");
        }
        return heap_[0];
    }

    Post extractMin(long long* opCount = nullptr) {
        if (heap_.empty()) {
            throw std::runtime_error("MinHeap underflow: cannot extractMin from an empty heap.");
        }
        Post minPost = heap_[0];
        heap_[0] = heap_[heap_.size() - 1];
        heap_.pop_back();
        if (!heap_.empty()) {
            siftDown(0, opCount);
        }
        return minPost;
    }

    bool isEmpty() const { return heap_.empty(); }
    int size() const { return heap_.size(); }
    void clear() { heap_.clear(); }

    /**
     * Finds a scheduled post by ID (linear scan O(n) for draft editing).
     */
    bool findById(int postId, Post& outPost) const {
        for (int i = 0; i < heap_.size(); ++i) {
            if (heap_[i].id == postId) {
                outPost = heap_[i];
                return true;
            }
        }
        return false;
    }

    /**
     * Updates an existing scheduled post by ID and restores heap property in O(n).
     */
    bool updateById(const Post& updated) {
        for (int i = 0; i < heap_.size(); ++i) {
            if (heap_[i].id == updated.id) {
                heap_[i] = updated;
                // Rebuild heap bottom-up in O(n) to handle any timestamp change cleanly
                for (int k = (heap_.size() / 2) - 1; k >= 0; --k) {
                    siftDown(k);
                }
                return true;
            }
        }
        return false;
    }

    DynamicArray<Post> getAllElements() const {
        return heap_;
    }
};

#endif // MIN_HEAP_HPP
