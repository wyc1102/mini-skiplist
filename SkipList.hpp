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
        Node(T value) : _next(std::vector<T>()), _value(value) { }
    };

    // data
    Node* _head = new Node(std::vector<Node*>(MAX_LEVEL, nullptr));
    int _size = 0;
    std::vector<Node*> _update = std::vector<Node*>(MAX_LEVEL, nullptr);

    // random
    std::random_device _rd;
    std::mt19937 _gen { _rd() };
    std::uniform_int_distribution<> _dis { 0, MAX_LEVEL - 1 };

    // methods
    Node* find(const T& value) const;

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

// private
template <typename T>
SkipList<T>::Node* SkipList<T>::find(const T& value) const
{
}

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

    Node* cur = _head;
    int cur_level = MAX_LEVEL - 1;
    while (cur_level >= 0) {
        while (cur->_next[cur_level] && cur->_next[cur_level]->_value < value) {
            cur = cur->_next[cur_level];
        }
        if (cur->_next[cur_level] && cur->_next[cur_level]->_value == value) {
            delete node;
            return;
        }
        _update[cur_level] = cur;
        cur_level--;
    }
    // TODO: 没有完成,接下来应该执行插入逻辑
}

}
#endif