1. 四次 sizeof 为什么不同?WithVirtual 为什么比 NoVirtual 大?
   sizeof
   Base 8、Derived 8（无新增成员）、NoVirtual 4、
   WithVirtual 16（vptr 8 + int 4 + 对齐填充 4）。
   对象里的是 vptr；vtable 在静态存储区，每个多态类一张。
   单继承下 Derived 对象的 vptr 指向 Derived 的 vtable，
   不是 Base 的 vtable。

2. 为什么 Base 构造里调用 f() 打印的是 Base::f,而 Derived 构造里打印 Derived::f?
   Base 构造里调 Base::f，是因为构造 Base 子对象时
   对象的动态类型还是 Base，vptr 指向 Base vtable；
   Derived 构造时 vptr 已切到 Derived vtable，所以调到 Derived::f。

3. 析构顺序为什么是 Derived 然后 Base?
   析构顺序与构造相反：先 Derived 后 Base。
   Derived 析构时 vptr 指向 Derived vtable；进入 Base 析构前
   切回 Base vtable，因此 Base 析构里调 Base::f。

4. 单继承下只有一个 vptr 吗？多重继承呢?
   单继承一般一个 vptr；多重继承下每个带虚函数的基类子对象
   通常各有一个 vptr（多个 vptr），并伴随指针调整。
   vtable 布局属于 ABI 细节，标准不规定。