#ifndef HASH_MAP_HPP
#define HASH_MAP_HPP

#include "DynamicArray.hpp"
#include "Post.hpp"
#include <string>

struct HashtagEntry {
    std::string tag;
    int frequency;
    DynamicArray<int> postIds;

    HashtagEntry() : frequency(0) {}
    explicit HashtagEntry(const std::string& t) : tag(t), frequency(0) {}
};

/**
 * Hash Map with Separate Chaining storing lowercase hashtags, frequencies,
 * and associated post IDs.
 */
class HashtagHashMap {
private:
    struct Node {
        HashtagEntry entry;
        Node* next;
        explicit Node(const std::string& t) : entry(t), next(nullptr) {}
    };

    Node** buckets_;
    int bucketCount_;
    int numEntries_;

    unsigned long long hashString(const std::string& s) const {
        // FNV-1a 64-bit hash
        unsigned long long h = 14695981039346656037ULL;
        for (size_t i = 0; i < s.size(); ++i) {
            h ^= static_cast<unsigned char>(s[i]);
            h *= 1099511628211ULL;
        }
        return h;
    }

    int getBucketIndex(const std::string& key, int mod) const {
        return static_cast<int>(hashString(key) % static_cast<unsigned long long>(mod));
    }

    void rehash(int newBucketCount) {
        Node** newBuckets = new Node*[newBucketCount];
        for (int i = 0; i < newBucketCount; ++i) {
            newBuckets[i] = nullptr;
        }

        for (int i = 0; i < bucketCount_; ++i) {
            Node* curr = buckets_[i];
            while (curr != nullptr) {
                Node* next = curr->next;
                int newIdx = getBucketIndex(curr->entry.tag, newBucketCount);
                curr->next = newBuckets[newIdx];
                newBuckets[newIdx] = curr;
                curr = next;
            }
        }

        delete[] buckets_;
        buckets_ = newBuckets;
        bucketCount_ = newBucketCount;
    }

    bool containsPostId(const DynamicArray<int>& ids, int postId) const {
        for (int i = 0; i < ids.size(); ++i) {
            if (ids[i] == postId) {
                return true;
            }
        }
        return false;
    }

public:
    explicit HashtagHashMap(int initialBuckets = 31)
        : buckets_(nullptr), bucketCount_(initialBuckets), numEntries_(0) {
        if (bucketCount_ < 7) {
            bucketCount_ = 7;
        }
        buckets_ = new Node*[bucketCount_];
        for (int i = 0; i < bucketCount_; ++i) {
            buckets_[i] = nullptr;
        }
    }

    ~HashtagHashMap() {
        clear();
        delete[] buckets_;
    }

    // Disable accidental shallow copy
    HashtagHashMap(const HashtagHashMap&) = delete;
    HashtagHashMap& operator=(const HashtagHashMap&) = delete;

    void clear() {
        for (int i = 0; i < bucketCount_; ++i) {
            Node* curr = buckets_[i];
            while (curr != nullptr) {
                Node* next = curr->next;
                delete curr;
                curr = next;
            }
            buckets_[i] = nullptr;
        }
        numEntries_ = 0;
    }

    /**
     * Inserts a hashtag or increments its frequency and records postId. O(1) average.
     */
    void insertOrIncrement(const std::string& rawTag, int postId, long long* opCount = nullptr) {
        std::string key = normalizeHashtag(rawTag);
        if (key.empty()) {
            return;
        }

        if (static_cast<double>(numEntries_ + 1) / bucketCount_ > 0.75) {
            rehash(bucketCount_ * 2 + 1);
        }

        int idx = getBucketIndex(key, bucketCount_);
        Node* curr = buckets_[idx];
        while (curr != nullptr) {
            if (opCount) ++(*opCount);
            if (curr->entry.tag == key) {
                if (!containsPostId(curr->entry.postIds, postId)) {
                    curr->entry.frequency += 1;
                    curr->entry.postIds.push_back(postId);
                }
                return;
            }
            curr = curr->next;
        }

        if (opCount) ++(*opCount);
        Node* newNode = new Node(key);
        newNode->entry.frequency = 1;
        newNode->entry.postIds.push_back(postId);
        newNode->next = buckets_[idx];
        buckets_[idx] = newNode;
        ++numEntries_;
    }

    /**
     * Looks up a hashtag (case-insensitive). O(1) average.
     */
    const HashtagEntry* lookup(const std::string& rawTag, long long* opCount = nullptr) const {
        std::string key = normalizeHashtag(rawTag);
        if (key.empty()) {
            return nullptr;
        }
        int idx = getBucketIndex(key, bucketCount_);
        Node* curr = buckets_[idx];
        while (curr != nullptr) {
            if (opCount) ++(*opCount);
            if (curr->entry.tag == key) {
                return &(curr->entry);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    /**
     * Returns all entries across all chains. O(m + B).
     */
    DynamicArray<HashtagEntry> getAllEntries() const {
        DynamicArray<HashtagEntry> result(numEntries_);
        for (int i = 0; i < bucketCount_; ++i) {
            Node* curr = buckets_[i];
            while (curr != nullptr) {
                result.push_back(curr->entry);
                curr = curr->next;
            }
        }
        return result;
    }

    int size() const { return numEntries_; }
    int bucketCount() const { return bucketCount_; }
};

#endif // HASH_MAP_HPP
