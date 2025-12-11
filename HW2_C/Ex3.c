#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 示例函数，可以根据需要修改
double f(double x) {
    // 例如：f(x) = x*x
    return x * x;
}

// 概率算法-估算积分∫[a,b] f(x)dx
// 用Hit-or-Miss蒙特卡洛方法
double monte_carlo_integration(double a, double b, double c, double d, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double x = a + (b - a) * ((double)rand() / RAND_MAX);
        double y = c + (d - c) * ((double)rand() / RAND_MAX);
        if (y <= f(x)) {
            count++;
        }
    }
    // 命中率*矩形面积为积分估计
    double rect_area = (b - a) * (d - c);
    return rect_area * ((double)count / n);
}

int main() {
    double a = 0.0, b = 1.0; // 区间[a,b]
    double c = 0.0, d = 1.0; // f(x)的范围[c,d]，这里假设f(x)在[0,1]
    int n = 1000000; // 随机采样点数

    srand((unsigned int)time(NULL));
    double result = monte_carlo_integration(a, b, c, d, n);

    printf("result: %.8f\n",result);
    return 0;
}
