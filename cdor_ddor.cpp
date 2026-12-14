#include <iostream>

class Temp {
public:
    Temp() {
        std::cout << "Temp()            默认构造 " << this << "\n";
    }
    Temp(const Temp& other) {          // 拷贝构造
        (void)other;
        std::cout << "Temp(const Temp&)  拷贝构造\n";
    }
    Temp& operator=(const Temp& other) {  // 拷贝赋值
        (void)other;
        std::cout << "operator=          拷贝赋值\n";
        return *this;
    }
    ~Temp() {
        std::cout << "~Temp()           析构 " << this << "\n";
    }
};

void take(Temp t) {                    // 传值：会调用拷贝构造
    std::cout << "inside take\n";
}

int main() {
    std::cout << "--- 1. 构造/析构顺序 ---\n";
    Temp t;
    {
        Temp t2;
    }                                  // t2 在这里析构

    std::cout << "--- 2. 拷贝构造 ---\n";
    Temp t3 = t;                       // 初始化新对象
    Temp t4(t);                        // 也是拷贝构造

    std::cout << "--- 3. 拷贝赋值 ---\n";
    t3 = t;                            // 两个已存在对象之间

    std::cout << "--- 4. 函数传值 ---\n";
    take(t);
    std::cout << "--- main 结束 ---\n";
    return 0;
}