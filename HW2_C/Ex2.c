#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// 函数：用Hit-or-Miss蒙特卡洛方法估计π
double estimate_pi(int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double x = (double)rand() / RAND_MAX;      // [0,1]
        double y = (double)rand() / RAND_MAX;      // [0,1]
        if (y <= sqrt(1 - x * x)) {
            count++;
        }
    }
    // 命中点的比率，乘以4就是π的估计
    return 4.0 * count / n;
}

int main() {
    // 设定重复次数和n取值
    int n_values[] = {100, 1000, 10000, 100000, 1000000};
    int n_tests = sizeof(n_values) / sizeof(n_values[0]);
    int repeat = 5; // 重复5次取平均值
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
