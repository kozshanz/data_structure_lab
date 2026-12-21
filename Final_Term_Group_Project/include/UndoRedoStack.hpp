#ifndef UNDO_REDO_STACK_HPP
#define UNDO_REDO_STACK_HPP

#include "DynamicArray.hpp"
#include "Post.hpp"

/**
 * Custom LIFO Stack implementation (replaces std::stack).
 */
template <typename T>
class LifoStack {
private:
    DynamicArray<T> data_;

public:
    void push(const T& item) {
        data_.push_back(item);
    }

    bool pop(T& outItem) {
        if (data_.empty()) {
            return false;
        }
        outItem = data_.back();
        data_.pop_back();
        return true;
    }

    bool peek(T& outItem) const {
        if (data_.empty()) {
            return false;
        }
        outItem = data_.back();
        return true;
    }

    void clear() {
        data_.clear();
    }

    bool isEmpty() const { return data_.empty(); }
    int size() const { return data_.size(); }
};

/**
 * Dual LIFO Stack manager for O(1) Undo / Redo on Post snapshots.
 */
class DraftUndoRedo {
private:
    LifoStack<Post> undoStack_;
    LifoStack<Post> redoStack_;

public:
    void reset() {
        undoStack_.clear();
        redoStack_.clear();
    }

    void recordEdit(const Post& previousSnapshot) {
        undoStack_.push(previousSnapshot);
        redoStack_.clear();
    }

    bool undo(Post& currentState) {
        Post prev;
        if (!undoStack_.pop(prev)) {
            return false;
        }
        redoStack_.push(currentState);
        currentState = prev;
        return true;
    }

    bool redo(Post& currentState) {
        Post next;
        if (!redoStack_.pop(next)) {
            return false;
        }
        undoStack_.push(currentState);
        currentState = next;
        return true;
    }

    int undoCount() const { return undoStack_.size(); }
    int redoCount() const { return redoStack_.size(); }
};

#endif // UNDO_REDO_STACK_HPP
