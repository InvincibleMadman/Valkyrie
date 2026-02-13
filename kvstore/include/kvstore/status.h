#ifndef KVSTORE_KVSTORE_STATUS_H_
#define KVSTORE_KVSTORE_STATUS_H_

#include <string>
#include <cstring>

namespace kvstore {

class Status {
public:
    Status() : state_(nullptr) {}
    ~Status() { delete[] state_; }
    
    // 复制构造函数和赋值操作
    Status(const Status& rhs);
    Status& operator=(const Status& rhs);
    
    // 静态工厂方法
    static Status OK() { return Status(); }
    static Status NotFound(const std::string& msg) {
        return Status(kNotFound, msg);
    }
    static Status Corruption(const std::string& msg) {
        return Status(kCorruption, msg);
    }
    static Status NotSupported(const std::string& msg) {
        return Status(kNotSupported, msg);
    }
    static Status InvalidArgument(const std::string& msg) {
        return Status(kInvalidArgument, msg);
    }
    static Status IOError(const std::string& msg) {
        return Status(kIOError, msg);
    }
    
    bool ok() const { return state_ == nullptr; }
    bool IsNotFound() const { return code() == kNotFound; }
    bool IsCorruption() const { return code() == kCorruption; }
    bool IsIOError() const { return code() == kIOError; }
    
    std::string ToString() const;
    
private:
    enum Code {
        kOk = 0,
        kNotFound = 1,
        kCorruption = 2,
        kNotSupported = 3,
        kInvalidArgument = 4,
        kIOError = 5
    };
    
    char* state_;
    
    Status(Code code, const std::string& msg);
    Code code() const {
        return (state_ == nullptr) ? kOk : static_cast<Code>(state_[4]);
    }
};

} // namespace kvstore
#endif //KVSTORE_KVSTORE_STATUS_H_
