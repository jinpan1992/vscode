# 环形缓冲区（C语言实现）

## 特性
- 基于字节（`uint8_t`）存储，适合串口/网络等场景。
- 使用 `head`（写指针）和 `tail`（读指针）实现循环复用。
- 通过 `size` 区分“空/满”状态，避免浪费一个槽位。
- 提供单字节和批量读写接口。

## 文件说明
- `ring_buffer.h`：对外接口与结构体定义。
- `ring_buffer.c`：实现代码。
- `demo.c`：简单示例。

## 编译运行
```bash
gcc -Wall -Wextra -std=c11 ring_buffer.c demo.c -o demo
./demo
```

## 时间复杂度
- `rb_push` / `rb_pop`：`O(1)`
- `rb_write` / `rb_read`：`O(n)`（n 为本次读写长度）
