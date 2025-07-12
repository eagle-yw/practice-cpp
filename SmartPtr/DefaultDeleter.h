
namespace practice {

template <typename  T>
struct DefaultDeleter { // 默认使用 delete 释放内存
    void operator()(T* p) const { delete p; }
};

template <typename  T>
struct DefaultDeleter<T[]> { // 偏特化
    void operator()(T* p) const { delete[] p; }
};

} // namespace practice