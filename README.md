# MiniSkiplist

一个使用 C++ 实现的轻量级跳表（Skip List），支持有序、唯一键值的插入、查询和删除。核心实现位于单头文件 `SkipList.hpp` 中，并配有基于 Google Test 的单元测试。

## 特性

- 模板化实现，可用于整数、字符串等可比较类型
- 支持 `insert`、`remove`、`contains`、`size` 和 `empty`
- 相同值只保存一次，重复插入不会改变容器大小
- 使用哨兵头节点和最多 32 层前向指针
- 测试覆盖基础操作、乱序数据、重复插入和随机操作

## 项目结构

```text
.
├── CMakeLists.txt
├── README.md
├── SkipList.hpp
└── test
    └── skiplist_test.cc
```

## 环境要求

- 支持 C++23 的编译器
- CMake 3.20 或更高版本
- Google Test

## 构建与测试

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

也可以直接运行测试程序：

```bash
./build/skiplist_test
```

当前测试共 8 项，覆盖：

- 空表状态
- 单值插入与查询
- 重复插入
- 乱序、极值和中间值查询
- 删除存在和不存在的值
- 删除后重新插入
- 与 `std::unordered_set` 对比的随机操作

## 使用示例

```cpp
#include "SkipList.hpp"

#include <iostream>

int main()
{
    Mini::SkipList<int> list;

    list.insert(10);
    list.insert(20);
    list.insert(10); // 重复值会被忽略

    std::cout << "size: " << list.size() << '\n';
    std::cout << "contains 20: " << list.contains(20) << '\n';

    if (list.remove(10)) {
        std::cout << "10 removed\n";
    }

    std::cout << "empty: " << list.empty() << '\n';
}
```

预期输出：

```text
size: 2
contains 20: 1
10 removed
empty: 0
```

该头文件不依赖外部库。在自己的项目中添加包含路径后即可使用：

```cmake
target_include_directories(your_target PRIVATE /path/to/MiniSkiplist)
```

## API

| 接口 | 返回值 | 说明 |
| --- | --- | --- |
| `void insert(const T& value)` | 无 | 插入值；值已存在时不重复插入 |
| `bool remove(const T& value)` | `true` / `false` | 删除成功返回 `true`，值不存在返回 `false` |
| `bool contains(const T& value) const` | `true` / `false` | 判断值是否存在 |
| `int size() const` | 元素数量 | 返回当前元素数量 |
| `bool empty() const` | `true` / `false` | 判断容器是否为空 |

模板类型 `T` 需要支持：

- `operator<`：维护节点顺序
- `operator==`：识别重复值及执行删除
- 可拷贝构造：插入时通过 `const T&` 复制值

## 实现说明

- 跳表由多层有序链表组成，底层链表包含所有元素。
- 每次插入时随机生成节点层数，层数范围为 `0` 到 `31`。
- 查询、插入和删除的平均时间复杂度为 `O(log n)`，最坏情况为 `O(n)`。
- 空间复杂度为 `O(n)`，每个节点保存 `1` 至 `32` 个前向指针。
- 删除节点时会先从所有相关层级解除链接，再释放节点内存。

## 当前限制

- 不允许重复键值。
- 不提供迭代器、范围查询、排名或相邻节点访问。
- 容器不是线程安全的，并发访问需要外部同步。
- 拷贝构造和拷贝赋值已禁用。
- 移动操作尚未纳入测试，移动后的对象不应继续使用。
