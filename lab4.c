// discrete structures lab 4
// youssef maged - 2504455
// youssef tarek - 2504453
// omar farghaly - 2504322

#include <stdio.h>

void div_mod(int a, int d, int *q, int *r) {
    *q = 0;
    *r = a;
    while (*r >= d) {
        *r = *r - d;
        *q = *q + 1;
    }
}

int gcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int extended_gcd(int a, int b, int *s, int *t) {
    if (b == 0) {
        *s = 1;
        *t = 0;
        return a;
    }
    int s1, t1;
    int d = extended_gcd(b, a % b, &s1, &t1);
    *s = t1;
    *t = s1 - (a / b) * t1;
    return d;
}

int to_decimal(const char *digits, int b) {
    int n = 0;
    for (int i = 0; digits[i] != '\0'; i++) {
        char c = digits[i];
        int d = (c >= '0' && c <= '9') ? (c - '0') : (c - 'A' + 10);
        n = n * b + d;
    }
    return n;
}

void div_mod_signed(int a, int d, int *q, int *r) {
    if (a >= 0) {
        div_mod(a, d, q, r);
        return;
    }
    int aq, ar;
    div_mod(-a, d, &aq, &ar);
    *q = -aq;
    *r = -ar;
    // this line fixes c's truncation so 0 <= r < d
    if (*r < 0) {
        *q = *q - 1;
        *r = *r + d;
    }
}

long long lcm(int a, int b) {
    return (long long)(a / gcd(a, b)) * b;
}

// q2 observation:
// lcm(46341, 46341): mult first overflows int, div first avoids it, answer fits in int
// lcm(100000, 99999): mult first overflows int, div first still overflows int (gcd = 1), answer needs long long

int congruent(int a, int b, int m) {
    int q, r;
    div_mod_signed(a - b, m, &q, &r);
    return r == 0;
}

int mod_inverse(int a, int m, int *inv) {
    int s, t;
    if (extended_gcd(a, m, &s, &t) != 1) {
        return 0;
    }
    *inv = ((s % m) + m) % m;
    return 1;
}

void solve_congruence(int a, int b, int m) {
    int g = gcd(a, m);
    if (b % g != 0) {
        printf("[Q3] %dx = %d (mod %d): no solution\n", a, b, m);
        return;
    }
    int a1 = a / g, b1 = b / g, m1 = m / g;
    int inv;
    mod_inverse(a1, m1, &inv);
    int x0 = (int)(((long long)b1 * inv) % m1);
    printf("[Q3] %dx = %d (mod %d): ", a, b, m);
    for (int k = 0; k < g; k++) {
        printf("%d ", x0 + k * m1);
    }
    printf("\n");
}

// q3 observation:
// inverse exists iff gcd(a, m) = 1 because a*s + m*t = 1 has integer solutions only then (bezout)
// ax = b (mod m) means ax + my = b so g = gcd(a, m) must divide b
// dividing by g gives 1 solution mod m/g, which is g solutions in 0..m-1

int main(void) {
    printf("[Q1] to_decimal(\"2B3EA\", 16) = %d\n", to_decimal("2B3EA", 16));
    printf("[Q1] to_decimal(\"30071\", 8) = %d\n", to_decimal("30071", 8));
    printf("[Q1] to_decimal(\"11110001\", 2) = %d\n", to_decimal("11110001", 2));
    printf("[Q1] to_decimal(\"765\", 8) = %d\n", to_decimal("765", 8));

    int q, r;
    div_mod_signed(47, 6, &q, &r);
    printf("[Q1] div_mod_signed(47, 6): q=%d, r=%d\n", q, r);
    div_mod_signed(-11, 3, &q, &r);
    printf("[Q1] div_mod_signed(-11, 3): q=%d, r=%d (c: q=%d, r=%d)\n", q, r, -11 / 3, -11 % 3);
    div_mod_signed(-101, 13, &q, &r);
    printf("[Q1] div_mod_signed(-101, 13): q=%d, r=%d (c: q=%d, r=%d)\n", q, r, -101 / 13, -101 % 13);

    printf("[Q2] lcm(120, 500) = %lld\n", lcm(120, 500));
    printf("[Q2] lcm(21, 6) = %lld\n", lcm(21, 6));
    printf("[Q2] lcm(97, 89) = %lld\n", lcm(97, 89));

    printf("[Q2] congruent(-11, 1, 3) = %d\n", congruent(-11, 1, 3));
    printf("[Q2] congruent(101, 2, 11) = %d\n", congruent(101, 2, 11));
    printf("[Q2] congruent(17, 5, 7) = %d\n", congruent(17, 5, 7));
    printf("[Q2] congruent(-101, 3, 13) = %d\n", congruent(-101, 3, 13));

    int a1 = 46341, b1 = 46341;
    printf("[Q2] lcm(46341, 46341): mult-first=%d, div-first=%lld\n", (a1 * b1) / gcd(a1, b1), lcm(a1, b1));
    int a2 = 100000, b2 = 99999;
    printf("[Q2] lcm(100000, 99999): mult-first=%d, div-first=%lld\n", (a2 * b2) / gcd(a2, b2), lcm(a2, b2));

    int inv;
    if (mod_inverse(4, 9, &inv)) printf("[Q3] mod_inverse(4, 9) = %d\n", inv);
    if (mod_inverse(3, 7, &inv)) printf("[Q3] mod_inverse(3, 7) = %d\n", inv);
    if (mod_inverse(101, 4620, &inv)) printf("[Q3] mod_inverse(101, 4620) = %d\n", inv);
    if (mod_inverse(7, 1000003, &inv)) printf("[Q3] mod_inverse(7, 1000003) = %d\n", inv);
    if (mod_inverse(4, 8, &inv)) printf("[Q3] mod_inverse(4, 8) = %d\n", inv);
    else printf("[Q3] mod_inverse(4, 8): no inverse\n");

    solve_congruence(3, 4, 7);
    solve_congruence(6, 9, 15);
    solve_congruence(4, 2, 6);
    solve_congruence(4, 1, 8);
    solve_congruence(5, 3, 10);

    return 0;
}
