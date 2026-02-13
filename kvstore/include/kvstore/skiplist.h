#ifndef KVSTORE_KVSTORE_SKIPLIST_H_
#define KVSTORE_KVSTORE_SKIPLIST_H_

#include <atomic>
#include <cstdlib>
#include <random>
#include "slice.h"

namespace kvstore {

class Arena;  // 前向声明

template<typename Key, typename Comparator>
class SkipList {
private:
    struct Node;
    
public:
    explicit SkipList(Comparator cmp, Arena* arena);
    
    // 禁止拷贝
    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;
    
    // 插入键值
    void Insert(const Key& key);
    
    // 检查键是否存在
    bool Contains(const Key& key) const;
    
    // 迭代器
    class Iterator {
    public:
        explicit Iterator(const SkipList* list);
        bool Valid() const;
        const Key& key() const;
        void Next();
        void Prev();
        void Seek(const Key& target);
        void SeekToFirst();
        void SeekToLast();
    private:
        const SkipList* list_;
        Node* node_;
    };
    
private:
    enum { kMaxHeight = 12 };
    
    Comparator const compare_;
    Arena* const arena_;  // 内存分配器
    
    Node* const head_;
    std::atomic<int> max_height_;  // 当前最大高度
    
    inline int GetMaxHeight() const {
        return max_height_.load(std::memory_order_relaxed);
    }
    
    // 随机生成高度
    int RandomHeight();
    
    // 查找小于等于key的节点
    Node* FindGreaterOrEqual(const Key& key, Node** prev) const;
    Node* FindLessThan(const Key& key) const;
    Node* FindLast() const;
    
    Node* NewNode(const Key& key, int height);
    bool Equal(const Key& a, const Key& b) const {
        return (compare_(a, b) == 0);
    }
};

} // namespace kvstore

#endif	//KVSTORE_KVSTORE_SKIPLIST_H_
