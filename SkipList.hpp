#ifndef SKIPLIST_HPP
#define SKIPLIST_HPP
#include <random>
#include <vector>
namespace Mini {
template <typename T>
class SkipList {
    static const int MAX_LEVEL = 32;

  private:
    struct Node {
        std::vector<Node*> next_;
        T value_;

        Node() : next_(std::vector<T>()) { }
        Node(std::vector<Node*> v) : next_(v) { }
        Node(T value) : next_(std::vector<Node*>()), value_(value) { }
    };

    // data
    Node* head_ = new Node(std::vector<Node*>(MAX_LEVEL, nullptr));
    int size_ = 0;
    std::vector<Node*> update_ = std::vector<Node*>(MAX_LEVEL, nullptr);

    // random
    std::random_device rd_;
    std::mt19937 gen_ { rd_() };
    std::uniform_int_distribution<> dis_ { 0, MAX_LEVEL - 1 };

  public:
    SkipList() = default;
    SkipList(const SkipList& other) = delete;
    SkipList(SkipList&& other) = default;
    SkipList& operator=(const SkipList& other) = delete;
    SkipList& operator=(SkipList&& other) = default;
    ~SkipList();

    void insert(const T& value);
    bool remove(const T& value); // 存在并成功remove返回true，否则返回false
    bool contains(const T& value) const;

    bool empty() const
    {
        return size() == 0;
    };
    int size() const
    {
        return size_;
    };
};

// public
template <typename T>
SkipList<T>::~SkipList()
{
    Node* cur = head_;
    while (cur) {
        Node* old = cur;
        cur = cur->next_[0];
        delete old;
    }
}
template <typename T>
void SkipList<T>::insert(const T& value)
{
    Node* node = new Node(value);
    int level = dis_(gen_);
    node->next_.resize(level + 1, nullptr);

    Node* cur = head_;
    int cur_level = MAX_LEVEL - 1;
    update_.clear();
    update_.resize(MAX_LEVEL, nullptr);
    while (cur_level >= 0) {
        while (cur->next_[cur_level] && cur->next_[cur_level]->value_ < value) {
            cur = cur->next_[cur_level];
        }
        if (cur->next_[cur_level] && cur->next_[cur_level]->value_ == value) {
            delete node;
            return;
        }
        if (cur_level <= level) {
            update_[cur_level] = cur;
        }
        cur_level--;
    }

    for (int i = 0; i <= level; i++) {
        node->next_[i] = update_[i]->next_[i];
        update_[i]->next_[i] = node;
    }
    size_++;
}

template <typename T>
bool SkipList<T>::remove(const T& value)
{
    Node* cur = head_;
    Node* target = nullptr;
    int cur_level = MAX_LEVEL - 1;
    update_.clear();
    update_.resize(MAX_LEVEL, nullptr);
    while (cur_level >= 0) {
        while (cur->next_[cur_level] && cur->next_[cur_level]->value_ < value) {
            cur = cur->next_[cur_level];
        }
        if (cur->next_[cur_level] && cur->next_[cur_level]->value_ == value) {
            update_[cur_level] = cur;
            target = cur->next_[cur_level];
        }
        cur_level--;
    }
    if (!target) {
        return false;
    }
    for (int i = 0; i < MAX_LEVEL; i++) {
        if (update_[i]) {
            update_[i]->next_[i] = target->next_[i];
        }
    }
    delete target;
    size_--;
    return true;
}

template <typename T>
bool SkipList<T>::contains(const T& value) const
{
    Node* cur = head_;
    int cur_level = MAX_LEVEL - 1;
    while (cur_level >= 0) {
        while (cur->next_[cur_level] && cur->next_[cur_level]->value_ < value) {
            cur = cur->next_[cur_level];
        }
        if (cur->next_[cur_level] && cur->next_[cur_level]->value_ == value) {
            return true;
        }
        cur_level--;
    }
    return false;
}

}
#endif