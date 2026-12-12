مزيان. قبل ما تبداو تقسيم الكود بيناتكم، خاصكم تتافقو على Architecture واحدة: يعني نفس `Structures`، نفس أسماء `Functions`، ونفس طريقة تمرير البيانات بين الملفات.

غادي نعطيكم تصميم مقترح لمشروع Push_swap، مناسب لجوج أشخاص، ويخلي كل واحد يخدم بوحدو بلا ما يتعارض الكود ديالو مع الآخر.

القاعدة الأساسية:

* الشخص A مسؤول عن Parsing وStack وOperations.

* الشخص B مسؤول عن Algorithms وDisorder وBenchmark.

* بجوج كتستعملو نفس `push_swap.h`.

### 1\. Project Structure

هاد هي البنية اللي نقترح تعتمدوا عليها:

```text
push_swap/
│
├── Makefile
├── README.md
│
├── include/
│   └── push_swap.h
│
├── src/
│   ├── main.c
│   │
│   ├── parsing/
│   │   ├── parse_args.c
│   │   ├── parse_numbers.c
│   │   └── validate_input.c
│   │
│   ├── stack/
│   │   ├── stack_init.c
│   │   ├── stack_utils.c
│   │   └── stack_free.c
│   │
│   ├── operations/
│   │   ├── swap.c
│   │   ├── push.c
│   │   ├── rotate.c
│   │   └── reverse_rotate.c
│   │
│   ├── algorithms/
│   │   ├── simple.c
│   │   ├── medium.c
│   │   ├── complex.c
│   │   ├── adaptive.c
│   │   └── algorithm_utils.c
│   │
│   ├── analysis/
│   │   ├── disorder.c
│   │   ├── coordinate_compression.c
│   │   └── benchmark.c
│   │
│   └── utils/
│       ├── error.c
│       └── is_sorted.c
│
└── bonus/
    ├── checker.c
    ├── checker_parse.c
    └── checker_operations.c
```

هاد التقسيم مقترح، ماشي شرط تلتازمو بنفس أسماء الملفات.

### 2\. الاتفاق على Structures

أقترح نستعملو Doubly Linked List لتمثيل Stack.

علاش؟

لأننا غادي نحتاجو بزاف:

* Push وPop.

* Rotate.

* Reverse Rotate.

* الوصول للعناصر بالترتيب.

والـ Doubly Linked List كتسمح لينا نحركو العناصر بسهولة.

### Structure 1: `t_node`

كل عنصر داخل Stack غادي يكون Node.

```c
typedef struct s_node
{
    int             value;
    int             index;
    struct s_node   *next;
    struct s_node   *prev;
}   t_node;
```

شرح كل field:

| Field | المعنى                            |
| ----- | --------------------------------- |
| value | الرقم الأصلي                      |
| index | الرتبة بعد Coordinate Compression |
| next  | العنصر الموالي                    |
| prev  | العنصر السابق                     |

مثلاً:

```text
A:

TOP
 ↓
[ 5 ] ⇄ [ 2 ] ⇄ [ 8 ] ⇄ [ 1 ]
```

`value` كتحتافظ بالرقم الأصلي، و`index` غادي نحتاجوه خصوصاً في Radix Sort.

### Structure 2: `t_stack`

هاد Structure كتمثل Stack كاملة.

```c
typedef struct s_stack
{
    t_node  *top;
    int     size;
}   t_stack;
```

عندنا:

* `top`: أول عنصر في Stack.

* `size`: عدد العناصر.

إذن غادي يكون عندنا:

```c
t_stack a;
t_stack b;
```

في البداية:

```text
A: 5  2  8  1
B: EMPTY

a.size = 4
b.size = 0
```

### Structure 3: `t_stats`

هذه خاصة بالـ Benchmark.

```c
typedef struct s_stats
{
    int sa;
    int sb;
    int ss;
    int pa;
    int pb;
    int ra;
    int rb;
    int rr;
    int rra;
    int rrb;
    int rrr;
}   t_stats;
```

كلما نفذنا عملية، نزيدو العداد ديالها.

مثلاً إذا نفذنا `ra` ثلاث مرات:

```text
stats.ra = 3
```

### Structure 4: `t_strategy`

باش نتافقو على أسماء الاستراتيجيات، نستعملو Enum.

```c
typedef enum e_strategy
{
    SIMPLE,
    MEDIUM,
    COMPLEX,
    ADAPTIVE
}   t_strategy;
```

عوض ما نستعملو Strings في كل مكان، نقدروا نستعملو:

```c
if (strategy == SIMPLE)
    simple_sort(ps);
```

### Structure 5: `t_ps`

هذه هي Structure الرئيسية التي تجمع معلومات البرنامج.

```c
typedef struct s_ps
{
    t_stack     a;
    t_stack     b;
    t_stats     stats;
    t_strategy  strategy;
    double      disorder;
    int         bench;
    int         print_ops;
}   t_ps;
```

شرحها:

| Field     | المسؤولية           |
| --------- | ------------------- |
| a         | Stack A             |
| b         | Stack B             |
| stats     | إحصائيات العمليات   |
| strategy  | الخوارزمية المختارة |
| disorder  | درجة الفوضى         |
| bench     | هل Benchmark مفعل؟  |
| print_ops | هل نطبع العمليات؟   |

علاش جمعنا كلشي في `t_ps`؟

باش ما نبقاوش نمررو 5 أو 6 Parameters لكل Function.

مثلاً:

```c
simple_sort(&ps);
```

بدلاً من:

```c
simple_sort(&a, &b, &stats, strategy, disorder);
```

وما نحتاجوش Global Variables.

### 3\. الاتفاق على Functions

دابا نحددو بالضبط شكون يكتب شنو.

### A. Parsing & Validation

الشخص A

| Function            | المسؤولية                              |
| ------------------- | -------------------------------------- |
| parse_args          | قراءة Arguments وتحديد Options         |
| parse_number        | تحويل String إلى int والتحقق من الحدود |
| validate_duplicates | اكتشاف الأرقام المكررة                 |
| validate_input      | التحقق من صحة المدخلات                 |
| print_error         | طباعة Error في stderr                  |

Prototypes:

```c
int     parse_args(int argc, char **argv, t_ps *ps);
int     parse_number(char *str, int *result);
int     validate_duplicates(t_stack *a);
int     validate_input(t_stack *a);
void    print_error(void);
```

مثلاً:

```bash
./push_swap --simple 5 2 8 1
```

`parse_args` غادي تحدد:

```text
strategy = SIMPLE
bench = 0
```

أما:

```bash
./push_swap 5 2 8 1
```

غادي تحدد:

```text
strategy = ADAPTIVE
bench = 0
```

### B. Stack Management

الشخص A

| Function         | المسؤولية                    |
| ---------------- | ---------------------------- |
| stack_init       | تهيئة Stack                  |
| stack_new_node   | إنشاء Node                   |
| stack_add_top    | إضافة Node في الأعلى         |
| stack_remove_top | إزالة Node من الأعلى         |
| stack_get_at     | الوصول إلى عنصر حسب Position |
| stack_clear      | تحرير جميع Nodes             |

Prototypes:

```c
void    stack_init(t_stack *stack);
t_node  *stack_new_node(int value);
void    stack_add_top(t_stack *stack, t_node *node);
t_node  *stack_remove_top(t_stack *stack);
t_node  *stack_get_at(t_stack *stack, int position);
void    stack_clear(t_stack *stack);
```

### C. Operations

الشخص A

هذه أهم Functions التي غادي يستعملها الشخص B.

| Function | العملية             |
| -------- | ------------------- |
| op_sa    | Swap A              |
| op_sb    | Swap B              |
| op_ss    | Swap A وB           |
| op_pa    | Push B إلى A        |
| op_pb    | Push A إلى B        |
| op_ra    | Rotate A            |
| op_rb    | Rotate B            |
| op_rr    | Rotate A وB         |
| op_rra   | Reverse Rotate A    |
| op_rrb   | Reverse Rotate B    |
| op_rrr   | Reverse Rotate A وB |

نتافقو أن جميع هذه Functions تستعمل نفس Parameter:

```c
void    op_sa(t_ps *ps);
void    op_sb(t_ps *ps);
void    op_ss(t_ps *ps);

void    op_pa(t_ps *ps);
void    op_pb(t_ps *ps);

void    op_ra(t_ps *ps);
void    op_rb(t_ps *ps);
void    op_rr(t_ps *ps);

void    op_rra(t_ps *ps);
void    op_rrb(t_ps *ps);
void    op_rrr(t_ps *ps);
```

اتفاق مهم بينكما:

كل Operation مسؤولة عن:

* تنفيذ الحركة على Stack.

* تحديث `stats`.

* طباعة اسم العملية في stdout عندما يكون `print_ops = 1`.

مثلاً `op_sa`:

* تبدل أول عنصرين.

* تزيد `stats.sa`.

* تطبع `sa` إذا كان الطبع مفعلاً.

وفي Checker نقدروا نستعملو نفس العمليات مع `print_ops = 0`.

هكذا ما نحتاجوش نكتبوا منطق العمليات مرتين.

### 4\. Algorithms

الشخص B

هنا غادي يستعمل الشخص B Functions التي وفرها الشخص A.

| Function      | المسؤولية               |
| ------------- | ----------------------- |
| simple_sort   | Simple Algorithm        |
| medium_sort   | Medium Algorithm        |
| complex_sort  | Complex Algorithm       |
| adaptive_sort | اختيار Algorithm مناسبة |
| is_sorted     | التحقق هل A مرتبة       |
| find_min      | إيجاد أصغر قيمة         |
| find_max      | إيجاد أكبر قيمة         |

Prototypes:

```c
void    simple_sort(t_ps *ps);
void    medium_sort(t_ps *ps);
void    complex_sort(t_ps *ps);
void    adaptive_sort(t_ps *ps);

int     is_sorted(t_stack *stack);
int     find_min(t_stack *stack);
int     find_max(t_stack *stack);
```

مثلاً:

```c
void simple_sort(t_ps *ps)
{
    /* Use op_sa, op_pb, op_pa, etc. */
}
```

ما يكتبش الشخص B من جديد كيفاش كتخدم `op_sa`، وإنما يستعملها فقط.

### 5\. Disorder & Coordinate Compression

الشخص B

| Function               | المسؤولية                |
| ---------------------- | ------------------------ |
| calculate_disorder     | حساب Disorder            |
| coordinate_compression | إعطاء Index لكل Node     |
| get_rank               | تحديد رتبة قيمة          |
| get_total_pairs        | حساب عدد الأزواج الممكنة |

Prototypes:

```c
double  calculate_disorder(t_stack *a);
void    coordinate_compression(t_stack *a);
int     get_rank(t_stack *a, int value);
```

مثلاً:

```text
Original:

50  10  30  20

After Compression:

3   0   2   1
```

هذه الرتب هي التي غادي يحتاجها Complex Algorithm إذا اخترتما Radix Sort.

### 6\. Benchmark

الشخص B

| Function             | المسؤولية          |
| -------------------- | ------------------ |
| reset_stats          | تصفير Counters     |
| get_total_operations | حساب المجموع       |
| print_benchmark      | عرض الإحصائيات     |
| get_strategy_name    | تحويل Enum إلى اسم |

Prototypes:

```c
void    reset_stats(t_stats *stats);
int     get_total_operations(t_stats *stats);
void    print_benchmark(t_ps *ps);
char    *get_strategy_name(t_strategy strategy);
```

مثلاً:

```text
[bench] Disorder: 35.00%
[bench] Strategy: Medium
[bench] Total operations: 120
```

كل هذه المعلومات تخرج من `stderr`.

### 7\. Main Function: كيفاش غادي يتجمع كلشي؟

اتفاق مشترك

`main.c` مسؤولية مشتركة في التصميم، ويمكن للشخص A يكتبه مع مراجعة الشخص B.

الترتيب المنطقي:

```text
main()
  |
  v
Initialize t_ps
  |
  v
parse_args()
  |
  v
validate_input()
  |
  v
calculate_disorder()
  |
  v
Choose Strategy
  |
  v
Execute Sorting Algorithm
  |
  v
print_benchmark() if enabled
  |
  v
free memory
  |
  v
return
```

مثلاً:

```c
int main(int argc, char **argv)
{
    t_ps ps;

    /* Initialize */
    /* Parse arguments */
    /* Validate input */
    /* Calculate disorder */
    /* Select strategy */
    /* Execute sorting */
    /* Print benchmark */
    /* Free memory */
    return (0);
}
```

مازال ما محتاجينش نكتبوا Implementation، غير نتافقو على Architecture.

### 8\. push_swap.h — العقد المشترك بينكما

هذا هو Header الذي خاص الشخصين يتافقو عليه.

يمكنكم اعتماد هذا كبداية:

```c

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

/* Node */
typedef struct s_node
{
    int             value;
    int             index;
    struct s_node   *next;
    struct s_node   *prev;
}   t_node;

/* Stack */
typedef struct s_stack
{
    t_node  *top;
    int     size;
}   t_stack;

/* Statistics */
typedef struct s_stats
{
    int sa;
    int sb;
    int ss;
    int pa;
    int pb;
    int ra;
    int rb;
    int rr;
    int rra;
    int rrb;
    int rrr;
}   t_stats;

/* Strategies */
typedef enum e_strategy
{
    SIMPLE,
    MEDIUM,
    COMPLEX,
    ADAPTIVE
}   t_strategy;

/* Main Context */
typedef struct s_ps
{
    t_stack     a;
    t_stack     b;
    t_stats     stats;
    t_strategy  strategy;
    double      disorder;
    int         bench;
    int         print_ops;
}   t_ps;

/* Parsing */
int     parse_args(int argc, char **argv, t_ps *ps);
int     parse_number(const char *str, int *result);
int     validate_duplicates(t_stack *a);
int     validate_input(t_stack *a);
void    print_error(void);

/* Stack */
void    stack_init(t_stack *stack);
t_node  *stack_new_node(int value);
void    stack_add_top(t_stack *stack, t_node *node);
t_node  *stack_remove_top(t_stack *stack);
t_node  *stack_get_at(t_stack *stack, int position);
void    stack_clear(t_stack *stack);

/* Operations */
void    op_sa(t_ps *ps);
void    op_sb(t_ps *ps);
void    op_ss(t_ps *ps);
void    op_pa(t_ps *ps);
void    op_pb(t_ps *ps);
void    op_ra(t_ps *ps);
void    op_rb(t_ps *ps);
void    op_rr(t_ps *ps);
void    op_rra(t_ps *ps);
void    op_rrb(t_ps *ps);
void    op_rrr(t_ps *ps);

/* Algorithms */
void    simple_sort(t_ps *ps);
void    medium_sort(t_ps *ps);
void    complex_sort(t_ps *ps);
void    adaptive_sort(t_ps *ps);

/* Analysis */
double  calculate_disorder(t_stack *a);
void    coordinate_compression(t_stack *a);

/* Utilities */
int     is_sorted(t_stack *stack);
int     find_min(t_stack *stack);
int     find_max(t_stack *stack);

/* Benchmark */
void    reset_stats(t_stats *stats);
int     get_total_operations(t_stats *stats);
void    print_benchmark(t_ps *ps);
char    *get_strategy_name(t_strategy strategy);

#endif
```

هذا Draft أولي، وماشي ضروري تستعملوه حرفياً. راجعوا Prototypes مع Implementation قبل تثبيته.

### 9\. تقسيم الملفات والمسؤوليات النهائي

| الملفات               | الشخص المسؤول |
| --------------------- | ------------- |
| parsing/              | A             |
| stack/                | A             |
| operations/           | A             |
| algorithms/           | B             |
| analysis/             | B             |
| main.c                | مشترك         |
| push_swap.h           | مشترك         |
| Makefile              | مشترك         |
| README.md             | مشترك         |
| bonus/checker.c       | A             |
| bonus/checker_parse.c | B             |

### 10\. قواعد الاتفاق قبل البدء

هذه أهم 6 قواعد أنصحكما بتثبيتها:

* ممنوع تغيير اسم Function أو Parameters دون إخبار الشخص الآخر.

* `push_swap.h` هو المرجع المشترك.

* ممنوع استعمال Global Variables.

* Operations هي الوحيدة المسؤولة عن تنفيذ حركات Stack وتسجيلها.

* Algorithms تستعمل Operations ولا تعيد كتابة منطقها.

* أي تعديل على Structure يجب أن يتفق عليه الشخصان.

ملاحظة تقنية: في هذا التصميم استعملنا Doubly Linked List، وهذا يجعل عمليات التحريك الأساسية O(1). أما الوصول إلى عنصر حسب Position فيبقى O(n). يجب أخذ ذلك بعين الاعتبار عند تحليل الأداء.

### 11\. قبل أن تعتمدوا هذا التصميم

بغيت نتافق معاك على ثلاث اختيارات تقنية، لأن تغييرها لاحقاً قد يجبركما على تعديل عدد كبير من الملفات.

1\. شنو Structure اللي بغيتو تستعملو؟

Doubly Linked List (التصميم المقترح)

Array

2\. شنو Complex Algorithm اللي غادي تعتمدوا؟

Radix Sort + Coordinate Compression

Quick Sort Adaptation

مازال ما قررناش

3\. كيفاش نبغيو Functions يتبادلو البيانات؟

تمرير `t_ps *ps` (المقترح)

تمرير `t_stack *a`, `t_stack *b` وكل واحدة بوحدها

اعتماد الاختيارات

من بعد ما نتافقو على هاد الاختيارات، نقدروا نثبتوا `push_swap.h` ونتقسمو الملفات بشكل نهائي، وكل واحد يبدأ يخدم بلا ما ينتظر الآخر.



--------------------------------------------------------------------



# Order to write the parsing functions

Write them from the ones with no dependencies to the ones that need the rest.

## 1. `print_error` (`utils/error.c`)
- `void print_error(void)`: `write(2, "Error\n", 6);`
- It has no dependencies and is a one-liner, so do it first. Every failure path will call it.

## 2. `parse_number` (`parsing/parse_numbers.c`)
- `int parse_number(const char *str, int *result)`: returns 1 if valid, 0 if not. Use `const char *` as in the header (the table in section 3 says `char *`, and the header is the one that counts).
- Steps:
  1. Skip one optional `+` or `-` and remember the sign.
  2. Reject if no digit follows (`""`, `"-"`, `"+"`).
  3. Loop over digits only, with a `long` accumulator, and check against `INT_MAX` and `INT_MIN` **after every digit**.
  4. Reject if any non-digit remains (`4a`, `1.5`, `+-5`).
  5. Write `*result` only on success.
- Split the sign handling into a `static` helper so each function stays under 25 lines.
- Test on its own with a small `main`: `0`, `-0`, `+7`, `007`, `2147483647`, `-2147483648`, and the failures `2147483648`, `-2147483649`, `abc`, `1.5`, `-`, `+-5`, empty string.

## 3. `validate_duplicates` (`parsing/validate_input.c`)
- `int validate_duplicates(t_stack *a)`: return 1 if there are **no** duplicates, 0 if there is one. Pick this convention and keep it for all the validators.
- Two nested `while` loops over `t_node`, comparing `value`.
- It needs the stack structure, so you can test it with a hand-built list before the stack functions exist, or write it after step 1 of the stack work.

## 4. `validate_input` (`parsing/validate_input.c`)
- `int validate_input(t_stack *a)`: returns 0 if `a` is empty or `validate_duplicates` fails, otherwise 1.
- Remember that "flags only, no numbers" must be handled **in main before** calling this, because it must print nothing and not an error.

## 5. `parse_args` (`parsing/parse_args.c`)
This depends on the stack functions and on libft's `ft_split`, so do it last, after `stack_new_node`, `stack_add_bottom`, `stack_clear` and `free_tokens`.
- `int parse_args(int argc, char **argv, t_ps *ps)`: returns 1 on success, 0 on any failure.
- Static helpers inside the file:
  1. `static int is_flag(const char *s)`: true if it starts with `--`. A negative number like `-5` is not a flag.
  2. `static int apply_flag(const char *s, t_ps *ps)`: exact match against the 5 flags, setting `ps->strategy` or `ps->bench`. Return 0 for an unknown flag.
  3. `static int add_arg(char *arg, t_ps *ps)`: `ft_split(arg, ' ')`, fail on NULL or zero tokens, then for each token do `parse_number`, `stack_new_node`, `stack_add_bottom`. Free the tokens on every path.
- Main function: loop over `argv[1..]`, send flags to `apply_flag` and everything else to `add_arg`. The default strategy (`ADAPTIVE`) is set earlier in `ps_init`.

## Dependency summary

| Order | Function | Needs |
|---|---|---|
| 1 | `print_error` | nothing |
| 2 | `parse_number` | nothing |
| 3 | `validate_duplicates` | `t_stack`, `t_node` |
| 4 | `validate_input` | `validate_duplicates` |
| 5 | `parse_args` | `parse_number`, `stack_new_node`, `stack_add_bottom`, `free_tokens`, `ft_split` |

## After each function
- Run `norminette` on the file.
- Test it alone before moving on. A bug in `parse_number` is much cheaper to find now than inside the full pipeline.

Want me to write the C code for `parse_number` first, in Norm style?

---------------------------------------------------------------------------------------------

# `stack/stack_init.c`

This file holds exactly 5 functions, which is the Norm maximum, so nothing else can go in it.

**Include:** `#include "../../include/push_swap.h"` (this file is two folders deep).

## 1. `void stack_init(t_stack *stack)`
- Return if `stack` is NULL.
- Set `top = NULL`, `bottom = NULL`, `size = 0`.

## 2. `void ps_init(t_ps *ps)`
- Return if `ps` is NULL.
- Call `stack_init` on `&ps->a` and `&ps->b`.
- Zero the stats with libft's `ft_bzero(&ps->stats, sizeof(t_stats))`. That avoids writing 11 assignments.
- Set `strategy = ADAPTIVE`, `disorder = 0`, `bench = 0`, and **`print_ops = 1`**.
- `print_ops` is the important one. If it stays uninitialized, `ps` is a local variable in `main` and holds garbage, so operations print randomly or never.
- `parse_args` relies on this function for the default strategy, so it must not skip any field.

## 3. `t_node *stack_new_node(int value)`
- `malloc(sizeof(t_node))`, and **return NULL if it fails**. The caller checks for that.
- Set `value`, `index = -1` (meaning "not computed yet"), `next = NULL`, `prev = NULL`.
- Return the node.

## 4. `void stack_add_top(t_stack *stack, t_node *node)`
- Return if `stack` or `node` is NULL.
- Set `node->prev = NULL` and `node->next = stack->top`. This also wipes any stale links from a node that was removed from another stack.
- **If the stack was not empty:** set the old top's `prev` to `node`.
- **If the stack was empty:** the node is also the `bottom`.
- Set `stack->top = node`, then `size++`.

## 5. `void stack_add_bottom(t_stack *stack, t_node *node)`
It mirrors the previous function:
- Return if `stack` or `node` is NULL.
- Set `node->next = NULL` and `node->prev = stack->bottom`.
- **If the stack was not empty:** set the old bottom's `next` to `node`.
- **If it was empty:** the node is also the `top`.
- Set `stack->bottom = node`, then `size++`.

## Invariants to keep
- Empty stack: `top`, `bottom` are NULL and `size` is 0.
- One node: `top == bottom`, and its `next` and `prev` are NULL.
- `top->prev == NULL` and `bottom->next == NULL` always.

## Norm reminders
- Tabs for indentation, and a tab between the return type and the function name.
- Spaces around operators and after keywords (`if (`, `while (`).
- No `for`, no ternary, and 25 lines at most per function.
- Run `norminette src/stack/stack_init.c`.

## Test (throwaway file, not committed)
Write a small `main` with a function that prints the stack from `top` to `bottom`, and then from `bottom` to `top`.

| Scenario | Expected |
|---|---|
| `stack_init`, print | empty, size 0 |
| add `1`, `2`, `3` with `stack_add_bottom` | forward `1 2 3`, backward `3 2 1`, size 3 |
| add `1`, `2`, `3` with `stack_add_top` | forward `3 2 1`, backward `1 2 3` |
| add one node only | `top == bottom` |
| `stack_new_node(5)` | `value 5`, `index -1`, both links NULL |
| `ps_init`, then print `ps.print_ops`, `ps.strategy`, `ps.stats.pa` | `1`, `ADAPTIVE`, `0` |

If you compile it by hand, include libft because of `ft_bzero`:
```
cc -Wall -Wextra -Werror -I include -I libft test.c src/stack/stack_init.c libft/libft.a
```
This needs a C compiler on your machine. Without one, compile it on a campus machine, or in WSL.

Write the file and send it, and I'll review each function against the invariants above.

-------------------------------------------------------------------------------------------

# `stack/stack_utils.c`

This file holds 3 functions, so you have room for 2 more if you need them.

**Include:** `#include "../../include/push_swap.h"`

## 1. `t_node *stack_remove_top(t_stack *stack)`

**Goal:** detach the top node from the stack and return it. Don't free it, because the caller moves it to another stack (this is what `pb`, `pa` and `rra` use).

**Steps:**
1. Return NULL if `stack` is NULL or `stack->top` is NULL (empty stack).
2. Save the top node in a local variable, for example `node`.
3. Move `stack->top` to `node->next`.
4. **If a new top exists:** set its `prev` to NULL.
5. **If it doesn't exist** (the stack had one node, so it is now empty): set `stack->bottom` to NULL too.
6. Reset the removed node: `node->next = NULL` and `node->prev = NULL`.
7. `stack->size -= 1`.
8. Return `node`.

```
Before:   top → [A] ⇄ [B] ⇄ [C] ← bottom
After:    top → [B] ⇄ [C] ← bottom        returned: [A] (links NULL)

One node: top → [A] ← bottom
After:    top = NULL, bottom = NULL, size 0   returned: [A]
```

## 2. `t_node *stack_remove_bottom(t_stack *stack)`

The mirror image of the previous function:
1. Return NULL if `stack` is NULL or `stack->bottom` is NULL.
2. Save the bottom node.
3. Move `stack->bottom` to `node->prev`.
4. **If a new bottom exists:** set its `next` to NULL.
5. **If it doesn't:** the stack is now empty, so set `stack->top` to NULL.
6. Reset the removed node's `next` and `prev` to NULL.
7. `stack->size -= 1`, then return the node.

## 3. `t_node *stack_get_at(t_stack *stack, int position)`

**Goal:** read the node at a given place, without changing the stack. Position 0 is the top, and `size - 1` is the bottom.

**Steps:**
1. Return NULL if `stack` is NULL, `position < 0`, or `position >= stack->size`.
2. Start a pointer at `stack->top`.
3. Loop `position` times, moving the pointer to `->next` (use a `while`, since `for` is forbidden by the Norm).
4. Return the pointer.

This function is O(n), which matters for performance but not for correctness. Person B will use it to find where an element is, so make sure it never modifies anything.

## Common bugs to avoid
- **Forgetting the empty-stack case:** when the last node is removed, **both** `top` and `bottom` must become NULL. If you only clear one, the other points at a node that is gone, and the next add or rotate crashes.
- **Stale links on the returned node:** if `node->next` still points into the old stack, then `stack_add_top` (which overwrites the node's links) is safe, but a later check such as "is this node detached?" would lie. Always reset both.
- **Forgetting `size`:** a wrong `size` breaks every algorithm that uses it, and the bug is hard to see.
- **Freeing the node:** don't. A freed node that is then added to the other stack is a use-after-free.

## Norm reminders
- Tabs between the return type and the name, and a tab in declarations (`t_node	*node;`).
- Spaces around operators and after keywords (`if (`, `while (`).
- No `for`, no ternary, no trailing whitespace, one newline at the end of the file.
- Run `norminette src/stack/stack_utils.c`.

## Test (throwaway file, not committed)
Use `stack_init`, `stack_new_node` and `stack_add_bottom`, and write a print function that walks forward and backward.

| Scenario | Expected |
|---|---|
| remove from an empty stack (both functions) | NULL, no crash |
| stack `1 2 3`, `stack_remove_top` | returns 1, stack `2 3`, size 2, `top->prev` is NULL |
| stack `1 2 3`, `stack_remove_bottom` | returns 3, stack `1 2`, size 2, `bottom->next` is NULL |
| stack with one node, remove top | returns it, `top == bottom == NULL`, size 0 |
| stack with one node, remove bottom | the same result |
| remove until empty, then add again | the stack works as new |
| removed node | `next` and `prev` are NULL |
| `stack_get_at(s, 0)`, `(s, size - 1)` | first and last node |
| `stack_get_at(s, size)`, `(s, -1)`, NULL stack | NULL |

Write it and send it over, and I'll review each function against these steps.

-----------------------------------------------------------------------------------------------------------------

# `stack/stack_free.c`

This file holds 2 functions, so there is plenty of room.

**Include:** `#include "../../include/push_swap.h"`

## 1. `void stack_clear(t_stack *stack)`

**Goal:** free every node of a stack and leave the stack in the empty state. It's used on the error path (`error_exit`) and at the end of `main`, for both a and b.

**Steps:**
1. Return if `stack` is NULL.
2. Start a pointer at `stack->top`.
3. Loop while the pointer isn't NULL:
   - **save `node->next` in another variable first**
   - `free(node)`
   - move to the saved next node
4. Call `stack_init(stack)`, which resets `top`, `bottom` and `size`.

```
before:   top → [A] ⇄ [B] ⇄ [C] ← bottom
loop:     save B, free A  →  save C, free B  →  save NULL, free C
after:    top = NULL, bottom = NULL, size = 0
```

**Why the order matters:** `free(node)` followed by `node->next` reads freed memory, which is a use-after-free. That can crash, or it can work by luck on your machine and fail during evaluation. Save the next pointer first.

**Why step 4 matters:** after the loop, `top` and `bottom` still point at freed memory. If a later call (for example a second `stack_clear` in `main`) touches them, that's a double free. Resetting through `stack_init` makes calling it twice harmless.

**You need two variables:** the current node and the saved next.

## 2. `void free_tokens(char **tokens)`

**Goal:** free the result of `ft_split`, which is an array of strings ended by a NULL entry. `parse_args` calls it on every path after `ft_split`, including when a token is invalid.

**Steps:**
1. Return if `tokens` is NULL.
2. Use an index starting at 0. Loop while `tokens[i]` isn't NULL and free each string.
3. Free the array itself, `tokens`.

```
tokens → [ "12" , "-5" , "abc" , NULL ]
free "12", free "-5", free "abc", then free the array
```

**Pitfall:** freeing only the array leaks every string, and freeing the strings without the array leaks the array. Valgrind reports both.

**Check your libft's `ft_split`** returns an array ended with NULL. If it ends differently, the loop will read past the end.

## Norm reminders
- Tabs between the return type and the name, and in declarations.
- Spaces around operators and after keywords, no `for`, no trailing whitespace, single newline at the end of the file.
- Run `norminette src/stack/stack_free.c`.

## Test (throwaway file, not committed)

| Scenario | Expected |
|---|---|
| `stack_clear` on an empty or NULL stack | no crash |
| fill a stack with 5 nodes, `stack_clear` | `top` and `bottom` are NULL, `size` is 0 |
| `stack_clear` twice in a row | no crash, no double free |
| clear a, then add nodes to it again | works as a new stack |
| `free_tokens(NULL)` | no crash |
| `free_tokens(ft_split("1 2 3", ' '))` | no leak |

For leaks you need valgrind, which runs on Linux, so use WSL or a campus machine:
```
valgrind --leak-check=full ./test
```
The report should say `All heap blocks were freed -- no leaks are possible`.

Write the two functions and send them over, and I'll review them.

----------------------------------------------------------------------------------------------


# `parse_args`

**File:** `src/parsing/parse_args.c`, with exactly 5 functions (the Norm maximum): 4 `static` helpers and `parse_args`.
**Include:** `#include "../../include/push_swap.h"`, and `push_swap.h` must include `libft.h` (for `ft_split` and `ft_strncmp`).

Write the helpers first, from the simplest up, and test each one before the next.

## 1. `static int is_flag(const char *s)`
**Goal:** say whether an argument is a flag.
- Return 1 if the first **two** characters are `-` and `-`, otherwise 0.
- Check `s[0]` first and `s[1]` only if `s[0]` matched, so you never read past the end of a short string.
- `-5` is a number, not a flag. That is why you test two dashes.
- `--5` counts as a flag here, so it ends up as an unknown flag, which is an error. That is the right result, because `--5` is not a valid number anyway.

## 2. `static int apply_flag(const char *s, t_ps *ps)`
**Goal:** act on a flag, or reject it.
- `--simple`, `--medium`, `--complex`, `--adaptive`: set `ps->strategy` to `SIMPLE`, `MEDIUM`, `COMPLEX`, `ADAPTIVE`.
- `--bench`: set `ps->bench = 1`.
- Anything else: return 0.
- Return 1 when a flag matched.
- Compare with `ft_strncmp(s, "--simple", 9)`, using the **length plus one**. That includes the `'\0'` in the comparison, so `--simpleX` doesn't match.
- Count: five comparisons and five assignments is long for 25 lines. Compare the strategy flags in a short chain of `if` statements that each `return (1)`.
- **Norm trap:** a function can have only 4 parameters and 5 variables, which is fine here, but five `if` blocks of two lines each plus a final `return (0)` is already 11 lines, so you have room.
- Because each call overwrites `ps->strategy`, the **last strategy flag wins**. That's your documented policy.

## 3. `static int add_token(const char *tok, t_ps *ps)`
**Goal:** turn one text token into one node on stack a.
1. Declare an `int` for the parsed number and a `t_node *`.
2. `parse_number(tok, &value)`. If it returns 0, return 0.
3. `stack_new_node(value)`. If it returns NULL (malloc failed), return 0.
4. `stack_add_bottom(&ps->a, node)`, then return 1.
- **Always append at the bottom.** The first argument must be the top of the stack, and appending at the bottom keeps the original order. `stack_add_top` would reverse it.
- Don't free the node here. Once it is in the stack, `error_exit` frees it with the rest.

## 4. `static int add_arg(char *arg, t_ps *ps)`
**Goal:** handle one command-line argument, which may contain several numbers (`"1 2 3"`).
1. `ft_split(arg, ' ')` into a `char **`.
2. Return 0 if the result is NULL (malloc failure), **or** if `tokens[0]` is NULL. That second case is an empty string or only spaces, which you decided is an error.
3. Walk the tokens with a `while` loop and call `add_token` for each. If one returns 0, stop.
4. **Free the tokens on every path** with `free_tokens`, whether it succeeded or failed.
5. Return 1 on success, 0 on failure.

The usual leak is returning early before the free. A simple pattern is to store the result in a variable, always run `free_tokens`, and then return the variable.

## 5. `int parse_args(int argc, char **argv, t_ps *ps)`
**Goal:** go through all the arguments.
1. Return 0 if `ps` or `argv` is NULL.
2. Start an index at 1 (`argv[0]` is the program name).
3. While the index is below `argc`:
   - if `is_flag(argv[i])`: return 0 when `apply_flag` returns 0
   - otherwise: return 0 when `add_arg` returns 0
4. Return 1 at the end.

**What it does not do:**
- It doesn't set default values. `ps_init` already did that, so call `ps_init` **before** `parse_args` in `main`.
- It doesn't free the stack on failure. `error_exit` does that.
- It doesn't check duplicates or empty stacks. `validate_input` does that.
- It doesn't print anything.

## Decisions to write in the README
- the last strategy flag wins
- flags are accepted anywhere among the numbers
- an empty argument is an error
- `+5` is accepted as a number

## Norm reminders
- `static` helpers go above `parse_args`, and `push_swap.h` doesn't need their prototypes.
- No `for`, no ternary, tabs for indentation, spaces around operators.
- Run `norminette src/parsing/parse_args.c`.

## Test (throwaway file, not committed)
Write a `main` that calls `ps_init`, then `parse_args`, then prints the result, the strategy, `bench`, and the stack from top to bottom.

| Command | Expected |
|---|---|
| `3 1 2` | returns 1, stack `3 1 2` (3 on top) |
| `"3 1 2"` | same |
| `"1 2" 3 "4 5"` | stack `1 2 3 4 5` |
| `--bench` | returns 1, `bench` is 1, empty stack |
| `--simple --medium 3 2 1` | strategy `MEDIUM` |
| `--unknown 1 2` | returns 0 |
| `--5 1 2` | returns 0 |
| `1 "" 2` | returns 0 |
| `1 "   " 2` | returns 0 |
| `1 abc 2` | returns 0 |
| `-5 3` | returns 1, stack `-5 3` |

After every failing case, call `stack_clear` on a and run valgrind (WSL or a campus machine). There should be no leaks.

Build line for your test file:
```
cc -Wall -Wextra -Werror -I include -I libft test.c src/parsing/*.c src/stack/*.c libft/libft.a
```

Write the helpers one at a time and send each over, or send the whole file at the end. Both work for me.

-----------------------------------------------------------------------------------------------------------------------------------------

###### Bonus

# Bonus: the checker

## Files

The common instructions say bonus code goes in `_bonus` files, so I'd rename the files from the architecture document:

| File | Contents |
|---|---|
| `bonus/checker_bonus.h` | includes `../include/push_swap.h`, plus the prototypes below |
| `bonus/checker_read_bonus.c` | read stdin into a list of lines, free the list |
| `bonus/checker_exec_bonus.c` | validate a line, run it |
| `bonus/checker_bonus.c` | `main` and the OK/KO decision |

Keep the mandatory header untouched. The `bonus` rule in the Makefile will build `checker` from your shared sources (parsing, stack, operations, `error.c`) plus these files. It leaves out `main.c` and Person B's algorithms.

## Prototypes for `checker_bonus.h`

```c
int		read_instructions(t_list **lines);
void	free_lines(t_list *lines);
int		is_valid_instruction(const char *line);
int		exec_instruction(t_ps *ps, const char *line);
int		checker_is_sorted(t_stack *a);
```

`t_list` comes from your libft bonus functions. If your libft doesn't have them, define a small `t_line` struct (`char *text; struct s_line *next;`) in the header instead.

## Order to write

1. `checker_bonus.h` and the line reader (below)
2. `is_valid_instruction` and `exec_instruction`
3. `checker_is_sorted` and `main`
4. the Makefile `bonus` rule

## Step 1: `read_instructions`

**`int read_instructions(t_list **lines)`** returns 1 on success and 0 on failure.

- Loop: call `get_next_line(0)` (fd 0 is stdin) until it returns NULL.
- **Keep the `\n` in each stored line.** Then a valid line is exactly `"sa\n"`, `"rra\n"` and so on, and an unterminated last line, an empty line (`"\n"`) or a Windows `"sa\r\n"` all fail the exact match automatically. That is what the subject asks for, since each instruction must be followed by `\n`.
- For each line: create a node (`ft_lstnew(line)`) and append it (`ft_lstadd_back`). If the allocation fails, free that line, free the whole list, and return 0.
- Empty stdin gives an empty list and returns 1, because the subject's `OK` case with no instructions must work.
- Only read and store here. Don't validate or execute, because an invalid last line must produce `Error`, not a misleading `OK` or `KO`.

**`void free_lines(t_list *lines)`**: free every string and every node. Save `next` before each free, as in `stack_clear`. You can use `ft_lstclear(&lines, free)` if your libft has it.

## Checks before you start

- Is `get_next_line` part of your libft? The subject allows only `read`, `write`, `malloc`, `free`, `exit` and your own printf, so a GNL you wrote yourself is fine. If it's a separate project, copy it into `bonus/` or your libft, and make sure the Makefile builds it.
- Does GNL return the line with its `\n`? The standard one does.

## Test for step 1

Write a throwaway `main` that calls `read_instructions` and prints each line:

| Input | Expected |
|---|---|
| `printf "sa\nrb\n" \| ./test` | two lines, each with its newline |
| `printf "sa\nrb" \| ./test` | last line stored without `\n` |
| `printf "" \| ./test` | empty list, returns 1 |
| a very long input | no leak, no crash |

Run it in WSL or on a campus Linux machine, because PowerShell pipes can add `\r` before `\n`.

Write the header and `checker_read_bonus.c` and send them over, and I'll review them.