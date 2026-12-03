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
        std::vector<Node*> _next;
        T _value;

        Node() : _next(std::vector<T>()) { }
        Node(std::vector<Node*> v) : _next(v) { }
        Node(T value) : _next(std::vector<Node*>()), _value(value) { }
    };

    // data
    Node* _head = new Node(std::vector<Node*>(MAX_LEVEL, nullptr));
    int _size = 0;
    std::vector<Node*> _update = std::vector<Node*>(MAX_LEVEL, nullptr);

    // random
    std::random_device _rd;
    std::mt19937 _gen { _rd() };
    std::uniform_int_distribution<> _dis { 0, MAX_LEVEL - 1 };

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
        return _size;
    };
};

// public
template <typename T>
SkipList<T>::~SkipList()
{
    Node* cur = _head;
    while (cur) {
        Node* old = cur;
        cur = cur->_next[0];
        delete old;
    }
}
template <typename T>
void SkipList<T>::insert(const T& value)
{
    Node* node = new Node(value);
    int level = _dis(_gen);
    node->_next.resize(level + 1, nullptr);

    Node* cur = _head;
    int cur_level = MAX_LEVEL - 1;
    _update.clear();
    _update.resize(MAX_LEVEL, nullptr);
    while (cur_level >= 0) {
        while (cur->_next[cur_level] && cur->_next[cur_level]->_value < value) {
            cur = cur->_next[cur_level];
        }
        if (cur->_next[cur_level] && cur->_next[cur_level]->_value == value) {
            delete node;
            return;
        }
        if (cur_level <= level) {
            _update[cur_level] = cur;
        }
        cur_level--;
    }

    for (int i = 0; i <= level; i++) {
        node->_next[i] = _update[i]->_next[i];
        _update[i]->_next[i] = node;
    }
    _size++;
}

template <typename T>
bool SkipList<T>::remove(const T& value)
{
    Node* cur = _head;
    Node* target = nullptr;
    int cur_level = MAX_LEVEL - 1;
    _update.clear();
    _update.resize(MAX_LEVEL, nullptr);
    while (cur_level >= 0) {
        while (cur->_next[cur_level] && cur->_next[cur_level]->_value < value) {
            cur = cur->_next[cur_level];
        }
        if (cur->_next[cur_level] && cur->_next[cur_level]->_value == value) {
            _update[cur_level] = cur;
            target = cur->_next[cur_level];
        }
        cur_level--;
    }
    if (!target) {
        return false;
    }
    for (int i = 0; i < MAX_LEVEL; i++) {
        if (_update[i]) {
            _update[i]->_next[i] = target->_next[i];
        }
    }
    delete target;
    _size--;
    return true;
}

template <typename T>
bool SkipList<T>::contains(const T& value) const
{
    Node* cur = _head;
    int cur_level = MAX_LEVEL - 1;
    while (cur_level >= 0) {
        while (cur->_next[cur_level] && cur->_next[cur_level]->_value < value) {
            cur = cur->_next[cur_level];
        }
        if (cur->_next[cur_level] && cur->_next[cur_level]->_value == value) {
            return true;
        }
        cur_level--;
    }
    return false;
}

}
#endif