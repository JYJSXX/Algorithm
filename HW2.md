# HW2

> SA25011052 刘睿博

## Ex.1 若将y ← uniform(0, 1) 改为 y ← x, 则上述的算法估计的值是什么？

估计的值是$4\times\frac{\sqrt2}2=2\sqrt2$

---

## Ex2. 在机器上用$4 \int_{0}^{1} \sqrt{1-x^2} \, dx$估计π值，给出不同的n值及精度。

```C
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

double estimate_pi(int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double x = (double)rand() / RAND_MAX;      // [0,1]
        double y = (double)rand() / RAND_MAX;      // [0,1]
        if (y <= sqrt(1 - x * x)) {
            count++;
        }
    }
    return 4.0 * count / n;
}

int main() {
    int n_values[] = {100, 1000, 10000, 100000, 1000000};
    int n_tests = sizeof(n_values) / sizeof(n_values[0]);
    int repeat = 5; 
    srand((unsigned int)time(NULL));

    printf("   n         pi_estimate         absolute_error\n");
    printf("----------------------------------------------\n");
    for (int j = 0; j < n_tests; j++) {
        int n = n_values[j];
        double sum = 0.0;
        for (int k = 0; k < repeat; k++) {
            double pi = estimate_pi(n);
            sum += pi;
        }
        double avg_pi = sum / repeat;
        double abs_error = fabs(avg_pi - M_PI);
        printf("%8d   %.10f     %.10f\n", n, avg_pi, abs_error);
    }
    return 0;
}

```

```bash
   n         pi_estimate         absolute_error
----------------------------------------------
     100   3.1120000000     0.0295926536
    1000   3.1424000000     0.0008073464
   10000   3.1357600000     0.0058326536
  100000   3.1392480000     0.0023446536
 1000000   3.1417832000     0.0001905464
```

---

## Ex3. 设a, b, c和d是实数，且a ≤ b, c ≤ d, f:[a, b] → [c, d]是一个连续函数，写一概率算法计算积分$\int_{a}^{b} f(x) \, dx$

```C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double f(double x) {
    return x * x;
}

double monte_carlo_integration(double a, double b, double c, double d, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double x = a + (b - a) * ((double)rand() / RAND_MAX);
        double y = c + (d - c) * ((double)rand() / RAND_MAX);
        if (y <= f(x)) {
            count++;
        }
    }
    double rect_area = (b - a) * (d - c);
    return rect_area * ((double)count / n);
}

int main() {
    double a = 0.0, b = 1.0; 
    double c = 0.0, d = 1.0; 
    int n = 1000000; 

    srand((unsigned int)time(NULL));
    double result = monte_carlo_integration(a, b, c, d, n);

    printf("result: %.8f\n",result);
    return 0;
}

```

```bash
result: 0.33336900
```

---

## Ex4. 设ε,δ是(0,1)之间的常数，证明：

![image-20251212140356617](./assets/image-20251212140356617.png)
$$
令Z_i = \begin{cases} 
1, & \text{if } Y_i \le f(X_i) \\ 
0, & \text{if } Y_i > f(X_i) \\
\end{cases}
\\
则 E[Z_i]=I,Var[Z_i]=I(1-I)
$$
对于样本$h=\sum_{i=1}^nZ_i$
$$
E[h]=I\\
Var[h]=\frac{I(1-I)}n
$$
由切比雪夫不等式，$P(\left|h-I \right|<\epsilon)\ge1-\frac{Var[h]}{\epsilon^2}=1-\frac{I(1-I)}{n\epsilon^2}$

当$n\ge\frac{I(1-I)}{\epsilon^2\delta}$时，$P(\left|h-I \right|<\epsilon)\ge1-\frac{I(1-I)}{n\epsilon^2}\ge1-\delta$

---

## EX5. 用上述算法，估计整数子集1~n的大小，并分析n对估计值的影响。

```python
import random
import math

def set_count(X):
    k = 0
    S = set()
    a = random.randint(0,X)
    while True:
        k += 1
        S.add(a)
        a = random.randint(0,X)
        if a in S:
            break
    return k

def estimate_set_size(n, trials=100):
    estimates = []
    k = 0
    for _ in range(trials):
        k += set_count(n)
    k = k / trials
    mean_est = 2 * k * k / math.pi
    rel_err = abs(mean_est - n) / n
    print(f"n={n:7d}  mean_est={mean_est:10.2f}  rel_err={rel_err:10.6f}")

for n in [100, 1000, 10000, 100000, 1000000]:
    estimate_set_size(n, trials=10000)



```



![image-20251212145340514](./assets/image-20251212145340514.png)

随着n的增大，相对误差总体呈下降趋势。

## Ex6. 分析dlogRH的工作原理，指出该算法相应的u和v

```C
dlogRH(g, a, p) { // 求logg,pa, a = gx mod p，求x
	    // Sherwood算法
	    r ← uniform(0..p-2);
	    b ← ModularExponent(g, r, p); //求幂模b=gr mod p
	    c ← ba mod p; //((gr modp)(gxmodp))modp=gr+xmodp=c
	    y ← logg,pc; // 使用确定性算法求logp,gc, y=r+x
	    return (y-r) mod (p-1); // 求x
	}

```

首先引入随机变量r，然后计算幂模后得到$c\equiv g^{x+r}\mod p$，同样是均匀随机分布

之后使用确定性算法求出离散对数x+r，再减掉r还原出x

$u(a,r)=(a⋅g^r)\mod p$

$v(r,y)=(y−r)\mod p−1$

---

## Ex7. 写一Sherwood算法C，与算法A, B, D比较，给出实验结果。

```py
import random, math, statistics

def build_struct(n):
    vals = list(range(1, n+1))
    random.shuffle(vals)
    order = sorted(range(n), key=lambda k: vals[k])
    ptr = [None]*n
    for idx, pos in enumerate(order[:-1]):
        ptr[pos] = order[idx+1]
    ptr[order[-1]] = None
    head = order[0]
    return vals, ptr, head

def search(vals, ptr, x, i):
    steps = 0
    while i is not None and 0 <= i < len(vals) and x > vals[i]:
        i = ptr[i]
        steps += 1
    return steps

def alg_A(vals, ptr, head, x):
    return search(vals, ptr, x, head)

def alg_B(vals, ptr, head, x):
    m = int(math.ceil(math.sqrt(len(vals))))
    i = head; best = vals[i]
    for j in range(min(m, len(vals))):
        y = vals[j]
        if best < y <= x:
            i, best = j, y
    return search(vals, ptr, x, i)

def alg_C(vals, ptr, head, x):
    n = len(vals)
    t = int(math.ceil(math.sqrt(n)))
    samples = [random.randrange(n) for _ in range(t)]
    best, idx = -1, head
    for j in samples:
        v = vals[j]
        if v <= x and v > best:
            best, idx = v, j
    if best == -1:
        idx = min(samples, key=lambda j: vals[j])
    return search(vals, ptr, x, idx)

def alg_D(vals, ptr, head, x):
    i = random.randrange(len(vals))
    v = vals[i]
    if x < v: return search(vals, ptr, head, x)
    if x > v: return search(vals, ptr, i if ptr[i] is not None else head, x)
    return 0

def eval_once(n, trials=2000):
    vals, ptr, head = build_struct(n)
    res = {k: [] for k in "ABCD"}
    for _ in range(trials):
        x = random.randrange(1, n+1)
        res["A"].append(alg_A(vals, ptr, head, x))
        res["B"].append(alg_B(vals, ptr, head, x))
        res["C"].append(alg_C(vals, ptr, head, x))
        res["D"].append(alg_D(vals, ptr, head, x))
    return {k: statistics.mean(v) for k, v in res.items()}

for n in [1000, 10000, 100000]:
    print(n, eval_once(n))
```

```
1000 {'A': 498.127, 'B': 30.2235, 'C': 28.8425, 'D': 201.9}
10000 {'A': 5014.5125, 'B': 93.183, 'C': 96.3715, 'D': 1575.007}
100000 {'A': 50105.2855, 'B': 292.692, 'C': 320.6865, 'D': 15421.6395}
```

---

## Ex8.证明：当放置(k+1)th皇后时，若有多个位置是开放的,则算法QueensLV选中其中任一位置的概率相等。

设有m个开放的位置，则对于位置p

$$\begin{aligned}
P(\text{最终选中 } c_p) &= \frac{1}{p} \times \left(1 - \frac{1}{p+1}\right) \times \left(1 - \frac{1}{p+2}\right) \times \dots \times \left(1 - \frac{1}{m}\right) \\
&= \frac{1}{p} \times \frac{p}{p+1} \times \frac{p+1}{p+2} \times \dots \times \frac{m-1}{m}
\end{aligned}$$

---

## Ex9. 写一算法，求n=12~20时最优的StepVegas值。

```py
import random
import time
import statistics

def is_safe(board, row, col):
    n = len(board)
    # 检查列冲突
    for i in range(row):
        if board[i] == col:
            return False
    # 检查对角线冲突
    for i in range(row):
        if abs(board[i] - col) == abs(i - row):
            return False
    return True

def get_open_positions(board, row):
    n = len(board)
    open_positions = []
    for col in range(n):
        if is_safe(board, row, col):
            open_positions.append(col)
    return open_positions

def queens_lv(board, row, step_vegas):
    n = len(board)
    if row >= step_vegas:
        return True
    
    open_positions = get_open_positions(board, row)
    if not open_positions:
        return False
    
    # 随机选择一个开放位置
    col = random.choice(open_positions)
    board[row] = col
    return queens_lv(board, row + 1, step_vegas)

def queens_backtrack(board, row):
    n = len(board)
    if row >= n:
        return True
    
    for col in range(n):
        if is_safe(board, row, col):
            board[row] = col
            if queens_backtrack(board, row + 1):
                return True
            board[row] = -1  # 回溯
    
    return False

def queens_lv_backtrack(n, step_vegas):
    board = [-1] * n 
    if not queens_lv(board, 0, step_vegas):
        return False
    return queens_backtrack(board, step_vegas)

def measure_time(n, step_vegas, trials=100):
    times = []
    success_count = 0
    
    for _ in range(trials):
        start_time = time.perf_counter()
        success = queens_lv_backtrack(n, step_vegas)
        end_time = time.perf_counter()
        
        if success:
            times.append(end_time - start_time)
            success_count += 1
    
    if success_count == 0:
        return float('inf'), 0
    
    avg_time = statistics.mean(times)
    success_rate = success_count / trials
    return avg_time, success_rate

def find_optimal_step_vegas(n, max_step=None, trials=100):
    if max_step is None:
        max_step = n
    
    best_step = 0
    best_time = float('inf')
    results = []
    
    for step_vegas in range(max_step + 1):
        avg_time, success_rate = measure_time(n, step_vegas, trials)
        results.append((step_vegas, avg_time, success_rate))
        
        if success_rate > 0 and avg_time < best_time:
            best_time = avg_time
            best_step = step_vegas
    
    return best_step, best_time, results

print(f"{'n':>4} {'最优StepVegas':>15} {'平均时间(秒)':>18} {'成功率':>12}")
print("-" * 70)

for n in range(12, 21):
    max_step = min(n, int(n * 0.7))
    best_step, best_time, results = find_optimal_step_vegas(n, max_step=max_step, trials=200)
    
    best_success_rate = next((r[2] for r in results if r[0] == best_step), 0)
    
    print(f"{n:4d} {best_step:15d} {best_time:18.6f} {best_success_rate:12.2%}")

    for step_vegas in step_range:
        avg_nodes, success_rate = measure_nodes(n, step_vegas, trials)
        if success_rate > 0 and avg_nodes < best_nodes:
            best_nodes = avg_nodes
            best_step = step_vegas
    
    print(f"{n:4d} {best_step:12d} {best_nodes:15.2f}")


```

```
   n    stepVegas           平均节点数
--------------------------------------------------
  12            8           48.86
  13            9           46.38
  14            9           60.50
  15           10           82.88
  16           11           74.00
  17           11          158.38
  18           12          149.50
  19           13          149.67
  20           13          379.86
```

## Ex10. 与确定性算法相比较，并给出100~10000以内错误的比例。

```C
PrintPrimes{  //打印1万以内的素数
		   print 2，3；
		   n←5；
		    repeat
			if RepeatMillRab(n, )  then print n;
			n ←n+2;
	        until  n=10000;
	}

```

```py
import math
import random
import time

def Btest(a, n):
    s = 0
    t = n - 1
    while t % 2 != 1:
        t = t // 2
        s += 1
    x = pow(a, t, n)
    if x == 1 or x == n - 1:
        return True
    for _ in range(1, s):
        x = (x * x) % n
        if x == n - 1:
            return True
    return False

def MillRob(n):
    if n < 4:
        return n == 2 or n == 3
    a = random.randint(2, n - 2)
    return Btest(a, n)

def RepeatMillRab(n, k):
    for _ in range(k):
        if not MillRob(n):
            return False
    return True

def printPrimes(n):
    if n < 2: return 0
    if n == 2: return 1
    if n == 3: return 2
    x = 5
    cnt = 2
    while x <= n:
        k = int(math.log2(x))
        if RepeatMillRab(x, k):
            cnt += 1
        x += 2
    return cnt

def isPrime(x):
    if x == 2 or x == 3:
        return True
    if x < 2:
        return False
    limit = int(math.sqrt(x))
    for i in range(2, limit + 1):
        if x % i == 0:
            return False
    return True

def CalcPrimes(n):
    cnt = 0
    for x in range(2, n + 1):
        if isPrime(x):
            cnt += 1
    return cnt

def CalcPrimesmain(n1=10000, n2=100):
    return CalcPrimes(n1) - CalcPrimes(n2)

def printPrimesmain(n1=10000, n2=100):
    return printPrimes(n1) - printPrimes(n2)

def print_stats(n):
    print(f"range {n}")
    p_cnt = printPrimes(n)
    c_cnt = CalcPrimes(n)
    print(p_cnt)
    print(c_cnt)
    if p_cnt > 0:
        error = abs(c_cnt - p_cnt) / p_cnt
        print(f"error ratio: {error}")
    else:
        print("error ratio: 0")


def main():
    random.seed(time.time())
    print_stats(100)
    print_stats(1000)
    print_stats(10000)
    print("range 100~10000")
    c_main_res = CalcPrimesmain(10000, 100)
    p_main_res = printPrimesmain(10000, 100)
    print(c_main_res)
    print(p_main_res)
    error = abs(c_main_res - p_main_res) / p_main_res
    print(f"error ratio: {error}")

if __name__ == "__main__":
    main()
```

![image-20251216174811045](./assets/image-20251216174811045.png)

由于数据规模较小，选取的k (log2(n))较大，error ratio为0