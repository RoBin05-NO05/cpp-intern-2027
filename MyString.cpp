#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

class MyString {
public:
    MyString();
    explicit MyString(const char* s);
    MyString(const MyString& other);
    MyString& operator=(const MyString& other);
    ~MyString();
    bool operator==(const MyString& other) const; 
    char& operator[](size_t i) { return data_[i]; } 
    const char& operator[](size_t i) const { return data_[i]; } 
    MyString& operator+=(const MyString& other); 
    MyString(MyString&& other) noexcept;
    MyString& operator=(MyString&& other) noexcept;

    size_t size() const { return len; }
    const char* c_str() const { return data_; }

private:
    char* data_;
    size_t len;
};

void take(MyString s) { std::cout << "take: " << s.c_str() << "\n"; }

std::ostream& operator<<(std::ostream& os,const MyString& s); 
MyString operator+(const MyString& a, const MyString& b); 

int main() {
    MyString a("hello");
    MyString b = a;                  // 拷贝构造
    MyString c;
    c = a;                           // 拷贝赋值
    c = c;                           // 自赋值
    take(a);                         // 传值

    std::cout << a.c_str() << " " << a.size() << "\n";
    std::cout << b.c_str() << " " << b.size() << "\n";
    std::cout << c.c_str() << " " << c.size() << "\n";

    MyString empty;
    std::cout << "empty size=" << empty.size() << "\n";

    MyString s1("hello"), s2("hello"), s3("world");
    std::cout << s1 << " " << s2 << " " << s3 << "\n";   // hello hello world
    std::cout << (s1 == s2) << " " << (s1 == s3) << "\n"; // 1 0

    MyString x("hello"), y(" world");
    MyString z = x + y;
    std::cout << z << "\n";                    // hello world

    x += y;
    std::cout << x << " " << (x == z) << "\n"; // hello world 1

    x[0] = 'H';
    std::cout << x << "\n";                    // Hello world

    const MyString d("abc");
    std::cout << d[1] << "\n";                 // b

    MyString e("x");
    e += e;
    std::cout << e << "\n";                    // xx

        // 拷贝测试
    MyString copySrc("hello");
    MyString copyObj = copySrc;
    MyString copyDst;
    copyDst = copySrc;
    copyDst = copyDst;              // 自赋值
    take(copySrc);

    std::cout << copySrc.c_str() << " " << copySrc.size() << "\n";
    std::cout << copyObj.c_str() << " " << copyObj.size() << "\n";
    std::cout << copyDst.c_str() << " " << copyDst.size() << "\n";

    // 移动测试
    MyString moveSrc("hello");
    MyString moveObj = std::move(moveSrc);        // 移动构造
    std::cout << moveObj.c_str() << " " << moveObj.size() << "\n";
    std::cout << moveSrc.size() << "\n";

    MyString moveDst;
    moveDst = std::move(moveObj);                  // 移动赋值
    std::cout << moveDst.c_str() << " " << moveDst.size() << "\n";
    std::cout << moveObj.size() << "\n";

    moveDst = std::move(moveDst);                  // 自移动
    return 0;
}

MyString::MyString(){
    MyString::data_ = new char[1];
    MyString::data_[0] = '\0';
    MyString::len = 0;
}

MyString::MyString(const char* s){
    MyString::len = strlen(s);
    MyString::data_ = new char[len + 1];
    strcpy(data_, s);
}

MyString::MyString(const MyString& s){
    MyString::len = s.len;
    MyString::data_ = new char[len + 1];
    strcpy(MyString::data_, s.data_);
}

MyString& MyString::operator=(const MyString& other){
    if(this != &other){
        char* newData = new char[other.len + 1]; // 分配新内存
        strcpy(newData,other.data_); // 拷贝内容
        delete[] data_; // 释放旧内存
        len = other.len; // 接管新内存
        data_ = newData;
    }
    return *this;
}

MyString::~MyString(){
    delete[] MyString::data_;
}

bool MyString::operator==(const MyString& other) const {
    if(this == &other) return true;
    if(len != other.len) return false;
    bool is_same = !strcmp(data_, other.data_);
    return is_same;
}

std::ostream& operator<<(std::ostream& os, const MyString& s){
    os << s.c_str();
    return os;
}

MyString& MyString::operator+=(const MyString& other) {
    char* newData = new char[len + other.len + 1];
    strcpy(newData, data_);
    strcat(newData, other.data_);
    delete[] data_;
    data_ = newData;
    len = len + other.len;
    return *this;
}

MyString operator+(const MyString& a, const MyString& b) { 
    MyString result = a;
    result += b;
    return result;
}

MyString::MyString(MyString&& other) noexcept : data_(other.data_), len(other.len) {
    other.data_ = nullptr;
    other.len = 0;
}

MyString& MyString::operator=(MyString&& other) noexcept {
    if(this != &other){
        delete[] data_;
        data_ = other.data_;
        len = other.len;
        other.data_ = nullptr;
        other.len = 0;
    }
    return *this;
}