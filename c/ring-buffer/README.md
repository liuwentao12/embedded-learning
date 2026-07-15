# C 环形缓冲区（Ring Buffer）

一个固定容量、无动态内存的字节 FIFO，用来练习 C 语言指针、数组、结构体，以及嵌入式开发中常见的环形缓冲区设计。

这个版本同时保留单字节接口和批量接口。示例程序保持简单，完整边界测试放在独立测试文件中。

## 功能

- 单字节写入、读取和查看队首。
- 批量写入和读取，并返回实际处理的字节数。
- 查询空、满、已有数据量和剩余空间。
- 清空缓冲区，但不擦除底层存储区。
- 满时拒绝覆盖未读数据，空时拒绝读取。
- 固定容量，由调用者提供存储区，不使用动态内存。

## 为什么不直接使用普通数组

普通数组可以保存数据，但如果把它作为队列，并在每次读取首元素后搬移剩余元素，一次读取就可能复制多个字节。

环形缓冲区不搬移已有数据，只移动两个索引。索引到达数组末尾后回到起点，已经读过的位置便能再次使用，因此每次单字节读写都是常数时间操作。

## 核心状态

```c
typedef struct
{
    uint8_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ring_buffer_t;
```

- `buffer`：调用者提供的存储区。
- `capacity`：最多能够保存的字节数。
- `head`：下一次写入的位置。
- `tail`：下一次读取的位置。
- `count`：当前尚未读取的字节数。

索引通过下面的表达式回绕：

```c
index = (index + 1) % capacity;
```

`head == tail` 既可能表示空，也可能表示满，所以使用 `count` 区分：

```text
count == 0         -> 空
count == capacity  -> 满
```

## 接口

| 接口 | 作用 |
|---|---|
| `ring_buffer_init` | 绑定存储区并初始化状态 |
| `ring_buffer_clear` | 清空逻辑状态，不擦除存储区 |
| `ring_buffer_push` | 写入一个字节 |
| `ring_buffer_pop` | 读取并移除一个字节 |
| `ring_buffer_peek` | 查看队首但不移除 |
| `ring_buffer_write` | 尽可能批量写入，返回实际写入数 |
| `ring_buffer_read` | 尽可能批量读取，返回实际读取数 |
| `ring_buffer_is_empty` | 判断是否为空 |
| `ring_buffer_is_full` | 判断是否已满 |
| `ring_buffer_size` | 返回当前数据量 |
| `ring_buffer_free_space` | 返回剩余空间 |

批量接口允许部分成功。例如缓冲区只剩 2 个位置时，尝试写入 5 个字节会写入前 2 个并返回 `2`。

## 文件

```text
ring-buffer/
├── ring_buffer.h       # 数据结构和公共接口
├── ring_buffer.c       # 实现
├── main.c              # 简单用法演示
├── test_ring_buffer.c  # 完整行为和边界测试
├── Makefile
└── README.md
```

建议按以下顺序阅读：

1. 从 `ring_buffer.h` 了解数据结构和接口。
2. 阅读 `ring_buffer.c` 中的单字节 `push/pop`。
3. 再看批量 `write/read` 如何复用单字节接口。
4. 阅读短小的 `main.c`，最后再看完整测试。

## 编译和运行

```sh
make demo
make test
```

也可以直接编译：

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror \
    main.c ring_buffer.c -o build/ring-buffer-demo
./build/ring-buffer-demo
```

演示输出：

```text
write A B C: 3 bytes
single pop: A
write D E F: 3 bytes
after wrap: head=1 tail=1 count=5
push G rejected: buffer is full
batch read: B C D E F
```

测试覆盖正常读写、空读、满写、部分批量写入、`peek`、`clear`，以及 `head/tail` 回绕。

## 接口约定与限制

- `ring_buffer_init` 的 `rb`、`buffer` 必须有效，`capacity` 必须大于 `0`。
- 批量接口在 `length > 0` 时要求数据指针有效。
- 当前实现不是线程安全的。中断和主循环并发访问时，需要结合具体平台设计临界区或单生产者/单消费者模型。
- 当前批量接口通过复用单字节接口实现，重点是清晰和正确；后续可以使用分段 `memcpy` 优化连续数据吞吐。
