# HW2

> SA25011052 刘睿博

## Ex.1 若将y ← uniform(0, 1) 改为 y ← x, 则上述的算法估计的值是什么？

估计的值是$4\times\frac{\sqrt2}2=2\sqrt2$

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

## 