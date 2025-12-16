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