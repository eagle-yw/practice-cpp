#include <cstddef>
#include <print>

#include "SharedPtr.hpp"

class Base {
public:
    Base() { std::println("Base constructor"); }

    virtual ~Base() { std::println("Base destructor"); }

    virtual void foo(std::string&& msg) { std::println("Base foo {}", msg); }
};

class Drived : public Base {
public:
    Drived() { std::println("Drived constructor"); }

    ~Drived() { std::println("Drived destructor"); }

    void foo(std::string&& msg) override { std::println("Drived foo {}", msg); }
};

int main(int argc, char** argv) {
    {
        std::println("test shared pointer");
        auto basePtr0 = practice::SharedPtr<Base>(new Base());
        auto basePtr1 = basePtr0;
        basePtr0->foo("basePtr0");
        basePtr1->foo("basePtr1");
        (*basePtr0).foo("*basePtr0");
    }

    {
        auto basePtr2 = practice::SharedPtr<Base>(new Base());
        auto basePtr3 = std::move(basePtr2);
        auto basePtr4 = basePtr3;
        basePtr4->foo("basePtr4");
        auto basePtr5 = practice::SharedPtr<Base>();
        basePtr5 = basePtr4;
        auto basePtr6 = practice::SharedPtr<Base>(nullptr);
        basePtr6 = std::move(basePtr5);
    }

    {
        std::println("basePtr7");
        auto basePtr7 = practice::SharedPtr<Base>(new Drived());
    }
    {
        std::println("basePtr8");
        auto basePtr8 = practice::SharedPtr<Base>(new Drived(), [](Drived* p) { 
            std::println("basePtr8 delete");
            delete p; 
        });
    }
    return 0;
}