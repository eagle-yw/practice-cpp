#include <atomic>
#include <cstddef>
#include <print>

#include "DefaultDeleter.h"

namespace practice {

class CtlBlock {
public:
    CtlBlock() : ref_cnt_(1) { }

    CtlBlock(CtlBlock&& that) = delete;

    virtual ~CtlBlock() = default;

    void incref() { ref_cnt_.fetch_add(1); }
    void decref() {
        if (ref_cnt_.fetch_sub(1) == 1) {
            delete this;
        }
    }

private:
    std::atomic<int> ref_cnt_;
};

template <typename T, typename Deleter>
class CtlBlockImpl: public CtlBlock {
public:
    explicit CtlBlockImpl(T* ptr): ptr_(ptr){}
    explicit CtlBlockImpl(T* ptr, Deleter deleter): ptr_(ptr), deleter_(std::move(deleter)){}

    CtlBlockImpl(T&& that) = delete;

    ~CtlBlockImpl() override {
        deleter_(ptr_);
    }

private:
    T* ptr_;
    [[no_unique_address]] Deleter deleter_;
};

template <typename T>
class SharedPtr {
public:
    explicit SharedPtr(std::nullptr_t = nullptr) noexcept : ctl_block_(nullptr), ptr_(nullptr) {}

    template <typename Y>
    explicit SharedPtr(Y* ptr) {
        ctl_block_ = new CtlBlockImpl<Y, DefaultDeleter<Y>>(ptr);
        ptr_ = ptr;
    }

    template <typename Y, typename Deleter>
    explicit SharedPtr(Y* ptr, Deleter deleter) {
        ctl_block_ = new CtlBlockImpl<Y, Deleter>(ptr, std::move(deleter));
        ptr_ = ptr;
    }

    template <typename Y>
    SharedPtr(const SharedPtr<Y>& that) noexcept {
        std::println("copy constructor");
        if (this == &that) {
            return;
        }
        this->ctl_block_ = that.ctl_block_;
        this->ptr_ = that.ptr_;
        ctl_block_->incref();
    }

    template <typename Y>
    SharedPtr(SharedPtr<Y>&& that) noexcept {
        std::println("move constructor");
        if (this == &that) {
            return;
        }
        this->ctl_block_ = that.ctl_block_;
        this->ptr_ = that.ptr_;
        that.ctl_block_ = nullptr;
        that.ptr_ = nullptr;
    }

    template <typename Y>
    SharedPtr& operator=(const SharedPtr<Y>& that) noexcept {
        std::println("copy =");
        if (this == &that) {
            return *this;
        }
        this->ctl_block_ = that.ctl_block_;
        this->ptr_ = that.ptr_;
        ctl_block_->incref();
        return *this;
    }

    template<typename Y>
    SharedPtr& operator=(SharedPtr<Y>&& that) noexcept {
        std::println("move =");
        if (this == &that) {
            return *this;
        }
        this->ctl_block_ = that.ctl_block_;
        this->ptr_ = that.ptr_;
        that.ctl_block_ = nullptr;
        that.ptr_ = nullptr;
        return *this;
    }

    ~SharedPtr() {
        if (ctl_block_) {
            ctl_block_->decref();
        }
    }

    std::add_lvalue_reference_t<T> operator*() const noexcept { return *ptr_; }

    T* operator->() const noexcept { return ptr_; }

private:
    T* ptr_;
    CtlBlock* ctl_block_;
};

template <typename T>
class WeakPtr {};

template <typename T>
class EnableSharedFromThis {};

} // namespace practice