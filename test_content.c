#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100
#define SQUARE(x) ((x) * (x))
#define GREETING "hello"

// ---------- types and declarations ----------
typedef unsigned long ulong_t;

struct Point {
    int x;
    int y;
};

enum Color { RED, GREEN = 5, BLUE };

union Data{
    int i;
    float f;
    char c;
};

static const int global_limit = 0x7FFF;
extern volatile int hardware_flag;
int log_message(const char *fmt, ...);

// ---------- numbers ----------
void numbers(void) {
    int decimal = 42;
    int octal_num = 0755;
    int hex_lower = 0xff;
    int hex_upper = 0XAB;
    int hex_mixed = 0x1A2b;
    unsigned int u_val = 100u;
    long l_val = 123456L;
    unsigned long ul_val = 4000000000UL;
    long long ll_val = 9000000000LL;
    unsigned long long ull_val = 18000000000ULL;
    unsigned int hex_suffix = 0xFFu;

    double pi = 3.14159;
    double half = .5;
    float ratio = 2.5f;
    double big = 1e10;
    double small = 1.5e-3;
    double sci = 6.022E23;
    double plus_exp = 2.0e+8;
    long double precise = 3.14159265L;
    double trailing_dot = 10.;
}

// ---------- characters and strings ----------
void chars_and_strings(void) {
    char letter = 'A';
    char digit_char = '7';
    char space = ' ';
    char newline = '\n';
    char tab = '\t';
    char single_quote = '\'';
    char double_quote = '"';
    char backslash = '\\';
    char nul = '\0';
    char octal_char = '\101';
    char hex_char = '\x41';
    char slash_char = '/';

    const char *greeting = "Hello, World!";
    const char *empty = "";
    const char *escapes = "tab:\t newline:\n quote:\" backslash:\\";
    const char *numeric = "octal:\101 hex:\x41 nul:\0";
    const char *tricky = "// not a comment, /* nor this */, a += b";
    const char *single_in_string = "it's fine";
}

// ---------- operators ----------
int operators(int a, int b) {
    int sum = a + b;
    int diff = a - b;
    int prod = a * b;
    int quot = (b != 0) ? a / b : 0;
    int rem = a % 7;

    sum += 1;
    diff -= 2;
    prod *= 3;
    quot /= 4;
    rem %= 5;
    sum &= 0xFF;
    diff |= 0x10;
    prod ^= 0x0F;
    quot <<= 2;
    rem >>= 1;

    sum++;
    --diff;

    int bits = (a & b) | (a ^ b);
    int inverted = ~a;
    int shift_left = a << 3;
    int shift_right = a >> 2;

    int logic = (a == b && a != 0) || !(a < b);
    int compare = (a <= b) + (a >= b) + (a > b) + (a < b);

    int packed = a+++b;
    int negative =-1;
    int no_spaces=a*b+a/b-a%b;

    return sum + diff + prod + quot + rem + bits + inverted + shift_left
         + shift_right + logic + compare + packed + negative + no_spaces;
}

// ---------- control flow ----------
int control_flow(int n) {
    int total = 0;
    register int fast = 0;
    auto int local = 1;

    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            continue;
        } else if (i > 50) {
            break;
        } else {
            total += i;
        }
    }

    while (total > 100) {
        total -= 10;
    }

    do {
        total++;
    } while (total < 10);

    switch (n) {
        case 1:
            total = 1;
            break;
        case 2:
            total = 2;
            break;
        default:
            total = 0;
    }

    if (total < 0) {
        goto done;
    }
    total += fast + local;
done:
    return total;
}

// ---------- pointers, arrays, structs ----------
int pointers_and_structs(void) {
    struct Point p;
    struct Point *ptr = &p;
    int values[5] = {1, 2, 3, 4, 5};
    int *vp = values;
    int **pp = &vp;
    unsigned long size = sizeof(struct Point);

    p.x = 10;
    ptr->y = 20;
    *vp = values[2];
    **pp = values[4];
    return p.x + ptr->y + (int)size;
}

int main(void) {
    int result = operators(12, 5);
    printf("result = %d\n", result);
    printf("%s has %d chars\n", GREETING, 5);
    return 0;
}