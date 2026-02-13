#ifndef KVSTORE_KVSTORE_SLICE_H_
#define KVSTORE_KVSTORE_SLICE_H_

#include <cassert>
#include <cstddef>
#include <cstring>
#include <string>

namespace kvstore {

class Slice {
public:
    Slice() : data_(""), size_(0) {}
    Slice(const char* d, size_t n) : data_(d), size_(n) {}
    Slice(const std::string& s) : data_(s.data()), size_(s.size()) {}
    Slice(const char* s) : data_(s), size_(strlen(s)) {}
    
    const char* data() const { return data_; }
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    
    char operator[](size_t n) const {
        assert(n < size());
        return data_[n];
    }
    
    void clear() { data_ = ""; size_ = 0; }
    void remove_prefix(size_t n) {
        assert(n <= size());
        data_ += n;
        size_ -= n;
    }
    
    std::string ToString() const { return std::string(data_, size_); }
    
    // 比较操作
    int compare(const Slice& b) const;
    
private:
    const char* data_;
    size_t size_;
};

inline bool operator==(const Slice& x, const Slice& y) {
    return ((x.size() == y.size()) &&
            (memcmp(x.data(), y.data(), x.size()) == 0));
}

inline bool operator!=(const Slice& x, const Slice& y) {
    return !(x == y);
}

} // namespace kvstore

#endif //KVSTORE_KVSTORE_SLICE_H_
