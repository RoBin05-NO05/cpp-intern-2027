#include <iostream>

void byValue(int x) { x = 100; }   // 传值：改的是副本
void byRef(int& x)   { x = 100; }   // 传引用：改的是原对象

int main() {
    int a = 1, b = 2;

    // 1. 引用是 a 的别名，地址相同
    int& r = a;
    std::cout << "&a=" << &a << "  &r=" << &r << "\n";

    // 2. r = b 不是"重新绑定"，而是给 a 赋值
    r = b;
    std::cout << "a=" << a << "  b=" << b << "\n";   // a=2 b=2

    // 3. 指针可以改指向、可以为空；引用不行
    int* p = &a;
    p = &b;
    std::cout << "*p=" << *p << "\n";                // 2
    p = nullptr;
    std::cout << "p is null: " << (p == nullptr) << "\n";

    // 4. 传值 vs 传引用
    int x = 1;
    byValue(x);
    std::cout << "after byValue x=" << x << "\n";    // 1
    byRef(x);
    std::cout << "after byRef   x=" << x << "\n";    // 100

    return 0;
}