#include <iostream>

struct Base {
    Base() { std::cout << "Base ctor: "; f(); }
    virtual ~Base() { std::cout << "Base dtor: "; f(); }
    virtual void f() const { std::cout << "Base::f\n"; }
};

struct Derived : Base {
    Derived() { std::cout << "Derived ctor: "; f(); }
    ~Derived() override { std::cout << "Derived dtor: "; f(); }
    void f() const override { std::cout << "Derived::f\n"; }
};

struct NoVirtual { int x; };
struct WithVirtual {
    virtual void f() const {}
    int x;
};

int main() {
    std::cout << "sizeof(Base)        = " << sizeof(Base) << "\n";
    std::cout << "sizeof(Derived)     = " << sizeof(Derived) << "\n";
    std::cout << "sizeof(NoVirtual)   = " << sizeof(NoVirtual) << "\n";
    std::cout << "sizeof(WithVirtual) = " << sizeof(WithVirtual) << "\n";

    std::cout << "--- construct ---\n";
    Derived d;
    std::cout << "--- destroy ---\n";
}