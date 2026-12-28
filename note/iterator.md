1. vector 哪些操作会使 iterator 失效？
   - 扩容（size > capacity）：全部 iterator/指针/引用失效
   - push_back 不扩容：元素 iterator 仍有效，end() 失效
   - erase(pos)：pos 及其之后失效
   - insert(pos, ...)：扩容则全部失效，否则 pos 起失效
   - clear()：全部失效
   - 结论：任何修改操作后都不要持有旧迭代器

2. 为什么 erase 后用旧迭代器是 UB？
   erase 后该位置及其后的元素被移除/前移，旧迭代器不再指向容器中的有效元素（invalid/singular）。
   解引用它是 UB；erase 一般不释放内存，所以不一定是 UAF。
   扩容释放旧缓冲区后的解引用才是 heap-use-after-free。
   -D_GLIBCXX_DEBUG 报 "attempt to dereference a singular iterator"。

3. 循环中删除
   for (auto it = v.begin(); it != v.end(); ) {
       if (pred(*it)) it = v.erase(it);
       else ++it;
   }

4. vector / list / deque 区别
   vector：连续存储，扩容全部失效；erase/insert 从该位置起失效
   list：节点式，insert 不失效；erase 只失效被删元素；其他仍有效
   deque：两端 push 失效全部迭代器（已有引用通常仍有效）；中间插删范围更大