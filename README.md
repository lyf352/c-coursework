# C 语言课程作业

2026 秋《C 语言程序设计》课程作业，共 22 题。每个源文件都可以单独编译运行。第 01–10 题是基础练习，第 11–22 题对应实验六至十一，每次实验两题。

## 目录

| # | 文件 | 内容 | 主要知识点 |
|---|------|------|-----------|
| 01 | [01_quadratic_equation.c](src/01_quadratic_equation.c) | 一元二次方程求根 | 判别式分三种情况、`sqrt`、复数根、退化情形 |
| 02 | [02_score_average.c](src/02_score_average.c) | 三位评委的总分与平均分 | 浮点运算、强制类型转换保留一位小数 |
| 03 | [03_score_trim_mean.c](src/03_score_trim_mean.c) | 五位评委打分，去掉最高最低求平均 | 数组、输入合法性校验（0–100 循环重输）、最值 |
| 04 | [04_score_max_min.c](src/04_score_max_min.c) | n 位评委打分，求最高分与最低分 | 循环内实时比较，不存数组 |
| 05 | [05_score_max_min_array.c](src/05_score_max_min_array.c) | 同上，数组版 | 数组存全部打分、打印原始数据、边界校验 |
| 06 | [06_triangle_area.c](src/06_triangle_area.c) | 判断三边能否构成三角形并求面积 | 三角不等式、海伦公式 |
| 07 | [07_multiplication_table.c](src/07_multiplication_table.c) | 九九乘法表（下三角） | 双重 `while`、`%-3d` 对齐 |
| 08 | [08_narcissistic.c](src/08_narcissistic.c) | 找出 100–999 的全部水仙花数 | 整数拆位（`n/100`、`n/10%10`、`n%10`）、计数 |
| 09 | [09_menu_print.c](src/09_menu_print.c) | 打印一个菜单边框 | 字符画、`printf` 排版 |
| 10 | [10_diamond.c](src/10_diamond.c) | 用星号打印菱形 | 逐行硬编码，理解输出与形状的对应 |
| 11 | [11_score_ranking.c](src/11_score_ranking.c) | 实验六 · 10 位选手的得分与名次 | 平行数组、冒泡排序、并列名次 |
| 12 | [12_repeated_digit_sum.c](src/12_repeated_digit_sum.c) | 实验六 · 计算 a + aa + …，共 n 项 | 逐项递推、整数范围检查 |
| 13 | [13_judge_ranking.c](src/13_judge_ranking.c) | 实验七 · 按去掉最高分和最低分后的平均分排名 | 二维数组、选手编号与得分同步排序 |
| 14 | [14_matrix_diagonals.c](src/14_matrix_diagonals.c) | 实验七 · 分别求方阵主、副对角线的元素和 | 二维数组、行列下标 |
| 15 | [15_name_sort.c](src/15_name_sort.c) | 实验八 · 按字母顺序排列 10 位选手的姓名 | 字符串数组、`strcmp` 和 `strcpy` |
| 16 | [16_word_count.c](src/16_word_count.c) | 实验八 · 统计一行文字中的单词数 | 识别空格、制表符和换行，记录单词起点 |
| 17 | [17_player_records.c](src/17_player_records.c) | 实验九 · 按姓名和评委打分生成成绩表 | 结构体数组、去极值平均分、排序与并列名次 |
| 18 | [18_base_conversion.c](src/18_base_conversion.c) | 实验九 · 将十进制整数转为二、八、十六进制 | 递归、取余、负数处理 |
| 19 | [19_score_pointers.c](src/19_score_pointers.c) | 实验十 · 用指针录入并计算选手得分 | 结构体指针、指针运算、函数传参 |
| 20 | [20_string_length.c](src/20_string_length.c) | 实验十 · 用指针计算字符串的字节数 | 去掉行尾换行符、指针相减 |
| 21 | [21_contest_results.c](src/21_contest_results.c) | 实验十一 · 汇总选手资料、评委评分和最终名次 | 结构体、分步计算、同分排名 |
| 22 | [22_polynomial_sum.c](src/22_polynomial_sum.c) | 实验十一 · 计算两个多项式的和并打印结果 | 按指数存储系数、合并同类项、跳过零系数 |

## 几道题的做法

**01 一元二次方程**

除了 `a != 0` 的正常情况（判别式大于、等于、小于零分别处理，小于零时输出共轭复根），还处理了 `a == 0` 的退化：变成一次方程、或者 `0 = 0`、或者矛盾方程。输入用 `scanf` 的返回值判断，读不到三个数就报错退出。

**03 去掉最高最低分**

五位评委的分数先存进数组，输入时如果超出 0–100 就让人重输（`while` 循环卡住）。求平均时减掉最大值和最小值再除以 3。

**04 / 05 同一个问题的两种写法**

04 不存数组，读一个比一个，省内存但也看不到原始数据；05 先把所有分数存下来，回显一遍再算，输入数量有上限检查（`MAX_JUDGES`）。两道题放在一起，正好对比"流式处理"和"先存后算"的差别。

**08 水仙花数**

拆位是关键：`n / 100` 得百位，`n / 10 % 10` 得十位，`n % 10` 得个位。这里踩过坑——把 `n / 10 % 10` 写成 `n / 10`，153 会被算成 15，判断永远不成立，输出一个数都没有。

## 编译运行

单文件直接编译：

```bash
gcc src/01_quadratic_equation.c -o quadratic -lm
./quadratic
```

Windows 下用 MinGW 同理，`-lm` 可以省（只有用到 `sqrt` 之类的数学函数时才需要）。VC6 里新建 Win32 Console Application，把对应 `.c` 加进工程即可。

## 说明

- 仓库里的源码统一转成了 **UTF-8**，方便在 GitHub 和 VS Code 里直接看。如果要在 VC6 里编译，中文可能显示成乱码，把文件另存为 **GBK / ANSI** 就行。
- 在 Windows 终端里运行 UTF-8 版本时，如果中文提示乱码，可以先执行 `chcp 65001`。
- 题目来自课程作业和实验，代码是自己写的，文件按题号统一命名，保留原程序的解题逻辑。
