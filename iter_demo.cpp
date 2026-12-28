#include <iostream>
#include <vector>

int main() {
    // 1. 扩容：观察 data() 地址变化
    std::vector<int> v;
    v.reserve(2);
    v.push_back(1);
    v.push_back(2);

    int* p = v.data();
    auto it = v.begin();
    std::cout << "size=" << v.size() << " cap=" << v.capacity()
              << " data=" << static_cast<const void*>(p)
              << " *it=" << *it << "\n";

    v.push_back(3);   // 触发扩容

    std::cout << "size=" << v.size() << " cap=" << v.capacity()
              << " data=" << static_cast<const void*>(v.data()) << "\n";
    std::cout << "旧 p=" << static_cast<const void*>(p)
              << " 已悬空:it 已失效\n";

    // 2. erase：观察返回值 next 是否有效
    std::vector<int> w = {1, 2, 3, 4};
    auto it2 = w.begin() + 1;   // 指向 2
    auto next = w.erase(it2);   // erase 返回被删元素的下一个有效位置
    std::cout << "erase 后 next=" << *next << "\n";

    // 3. 故意使用失效迭代器（一次只取消注释一行）
    // std::cout << *it << "\n";    // 扩容后的失效迭代器
    // std::cout << *it2 << "\n";   // erase 后的失效迭代器

    return 0;
}