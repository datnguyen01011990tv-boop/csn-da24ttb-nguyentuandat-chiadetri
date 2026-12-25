#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#define MAX_ARRAY_SIZE 100000
#define MAX_BIG_DIGITS 2000
#define MAX_BIG_LIMBS 1024
#define BIG_BASE 10000
#define MAX_MATRIX_SIZE 16
#define MAX_MATRIX_VALUE 1000

typedef struct {
    int minValue;
    int maxValue;
} MinMax;

typedef struct {
    int digit[MAX_BIG_LIMBS];
    int length;
} BigInt;

static int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
    return 1;
}

static int parse_long_long(const char *text, long long *value) {
    char *end;
    long long result;

    while (isspace((unsigned char)*text)) {
        text++;
    }
    if (*text == '\0') {
        return 0;
    }

    errno = 0;
    result = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text) {
        return 0;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }

    *value = result;
    return 1;
}

static int read_long_long_value(const char *prompt, long long *value) {
    char buffer[256];
    while (1) {
        if (!read_line(prompt, buffer, sizeof(buffer))) {
            printf("Du lieu nhap qua dai hoac khong hop le. Vui long nhap lai.\n");
            continue;
        }
        if (parse_long_long(buffer, value)) {
            return 1;
        }
        printf("Gia tri khong hop le. Vui long nhap lai.\n");
    }
}

static int read_int_value(const char *prompt, int *value) {
    long long temporary;
    while (1) {
        read_long_long_value(prompt, &temporary);
        if (temporary >= INT_MIN && temporary <= INT_MAX) {
            *value = (int)temporary;
            return 1;
        }
        printf("Gia tri phai nam trong mien cua kieu int.\n");
    }
}

static int read_unsigned_long_long_value(const char *prompt,
                                         unsigned long long *value) {
    char buffer[256];
    char *end;
    unsigned long long result;

    while (1) {
        if (!read_line(prompt, buffer, sizeof(buffer))) {
            printf("Du lieu nhap qua dai hoac khong hop le. Vui long nhap lai.\n");
            continue;
        }

        char *start = buffer;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '-' || *start == '\0') {
            printf("So mu phai la so nguyen khong am. Vui long nhap lai.\n");
            continue;
        }

        errno = 0;
        result = strtoull(start, &end, 10);
        if (errno == ERANGE || end == start) {
            printf("So mu khong hop le. Vui long nhap lai.\n");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0') {
            printf("So mu khong hop le. Vui long nhap lai.\n");
            continue;
        }

        *value = result;
        return 1;
    }
}

static MinMax find_min_max(const int values[], int left, int right) {
    MinMax result;
    MinMax first;
    MinMax second;
    int middle;

    if (left == right) {
        result.minValue = values[left];
        result.maxValue = values[left];
        return result;
    }

    middle = left + (right - left) / 2;
    first = find_min_max(values, left, middle);
    second = find_min_max(values, middle + 1, right);

    result.minValue = first.minValue < second.minValue
                          ? first.minValue : second.minValue;
    result.maxValue = first.maxValue > second.maxValue
                          ? first.maxValue : second.maxValue;
    return result;
}

static void normalize_bigint(BigInt *number) {
    while (number->length > 1 && number->digit[number->length - 1] == 0) {
        number->length--;
    }
    if (number->length < 1) {
        number->length = 1;
        number->digit[0] = 0;
    }
}

static BigInt bigint_zero(void) {
    BigInt result;
    memset(&result, 0, sizeof(result));
    result.length = 1;
    return result;
}

static int bigint_from_string(const char *text, BigInt *number) {
    size_t length = strlen(text);
    size_t end;
    int index = 0;

    if (length == 0 || length > MAX_BIG_DIGITS) {
        return 0;
    }
    for (end = 0; end < length; end++) {
        if (!isdigit((unsigned char)text[end])) {
            return 0;
        }
    }

    *number = bigint_zero();
    end = length;
    while (end > 0) {
        size_t start = end >= 4 ? end - 4 : 0;
        int value = 0;
        size_t i;

        for (i = start; i < end; i++) {
            value = value * 10 + (text[i] - '0');
        }
        if (index >= MAX_BIG_LIMBS) {
            return 0;
        }
        number->digit[index++] = value;
        end = start;
    }

    number->length = index;
    normalize_bigint(number);
    return 1;
}

static BigInt bigint_add(const BigInt *a, const BigInt *b) {
    BigInt result = bigint_zero();
    int count = a->length > b->length ? a->length : b->length;
    long long carry = 0;
    int i;

    for (i = 0; i < count; i++) {
        long long sum = carry;
        if (i < a->length) sum += a->digit[i];
        if (i < b->length) sum += b->digit[i];
        result.digit[i] = (int)(sum % BIG_BASE);
        carry = sum / BIG_BASE;
    }
    result.length = count;
    if (carry > 0 && result.length < MAX_BIG_LIMBS) {
        result.digit[result.length++] = (int)carry;
    }
    normalize_bigint(&result);
    return result;
}

static BigInt bigint_subtract(const BigInt *a, const BigInt *b) {
    BigInt result = bigint_zero();
    int borrow = 0;
    int i;

    for (i = 0; i < a->length; i++) {
        int difference = a->digit[i] - borrow;
        if (i < b->length) difference -= b->digit[i];
        if (difference < 0) {
            difference += BIG_BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digit[i] = difference;
    }
    result.length = a->length;
    normalize_bigint(&result);
    return result;
}

static BigInt bigint_multiply_school(const BigInt *a, const BigInt *b) {
    BigInt result = bigint_zero();
    int i;

    if ((a->length == 1 && a->digit[0] == 0) ||
        (b->length == 1 && b->digit[0] == 0)) {
        return result;
    }

    result.length = a->length + b->length;
    if (result.length > MAX_BIG_LIMBS) {
        result.length = MAX_BIG_LIMBS;
    }

    for (i = 0; i < a->length; i++) {
        long long carry = 0;
        int j;
        for (j = 0; j < b->length && i + j < MAX_BIG_LIMBS; j++) {
            long long current = result.digit[i + j] +
                                (long long)a->digit[i] * b->digit[j] + carry;
            result.digit[i + j] = (int)(current % BIG_BASE);
            carry = current / BIG_BASE;
        }
        {
            int position = i + j;
            while (carry > 0 && position < MAX_BIG_LIMBS) {
                long long current = result.digit[position] + carry;
                result.digit[position] = (int)(current % BIG_BASE);
                carry = current / BIG_BASE;
                position++;
            }
        }
    }

    normalize_bigint(&result);
    return result;
}

static void bigint_split(const BigInt *number, int position,
                         BigInt *low, BigInt *high) {
    int i;

    *low = bigint_zero();
    *high = bigint_zero();

    low->length = number->length < position ? number->length : position;
    if (low->length < 1) low->length = 1;
    for (i = 0; i < low->length && i < number->length; i++) {
        low->digit[i] = number->digit[i];
    }

    if (number->length > position) {
        high->length = number->length - position;
        for (i = 0; i < high->length; i++) {
            high->digit[i] = number->digit[i + position];
        }
    }

    normalize_bigint(low);
    normalize_bigint(high);
}

static void bigint_add_shifted(BigInt *target, const BigInt *source,
                               int shift) {
    long long carry = 0;
    int i = 0;
    int position;

    while (i < source->length || carry > 0) {
        long long sum;
        position = i + shift;
        if (position >= MAX_BIG_LIMBS) return;

        sum = target->digit[position] + carry;
        if (i < source->length) sum += source->digit[i];
        target->digit[position] = (int)(sum % BIG_BASE);
        carry = sum / BIG_BASE;
        i++;
    }
    if (target->length < shift + source->length) {
        target->length = shift + source->length;
    }
    normalize_bigint(target);
}

static BigInt bigint_multiply_karatsuba(const BigInt *a, const BigInt *b) {
    BigInt aLow, aHigh, bLow, bHigh;
    BigInt sumA, sumB, z0, z1, z2, combined, result;
    int size = a->length > b->length ? a->length : b->length;
    int split;

    if (size <= 32) {
        return bigint_multiply_school(a, b);
    }

    split = size / 2;
    bigint_split(a, split, &aLow, &aHigh);
    bigint_split(b, split, &bLow, &bHigh);

    z0 = bigint_multiply_karatsuba(&aLow, &bLow);
    z2 = bigint_multiply_karatsuba(&aHigh, &bHigh);
    sumA = bigint_add(&aLow, &aHigh);
    sumB = bigint_add(&bLow, &bHigh);
    combined = bigint_multiply_karatsuba(&sumA, &sumB);
    z1 = bigint_subtract(&combined, &z0);
    z1 = bigint_subtract(&z1, &z2);

    result = bigint_zero();
    bigint_add_shifted(&result, &z0, 0);
    bigint_add_shifted(&result, &z1, split);
    bigint_add_shifted(&result, &z2, 2 * split);
    normalize_bigint(&result);
    return result;
}

static void bigint_print(const BigInt *number) {
    int i;
    printf("%d", number->digit[number->length - 1]);
    for (i = number->length - 2; i >= 0; i--) {
        printf("%04d", number->digit[i]);
    }
    printf("\n");
}

static int checked_multiply(long long a, long long b, long long *result) {
    if (a == 0 || b == 0) {
        *result = 0;
        return 1;
    }
    if ((a == -1 && b == LLONG_MIN) ||
        (b == -1 && a == LLONG_MIN)) {
        return 0;
    }

    if (a > 0) {
        if (b > 0 && a > LLONG_MAX / b) return 0;
        if (b < 0 && b < LLONG_MIN / a) return 0;
    } else {
        if (b > 0 && a < LLONG_MIN / b) return 0;
        if (b < 0 && a < LLONG_MAX / b) return 0;
    }

    *result = a * b;
    return 1;
}

static int fast_power(long long base, unsigned long long exponent,
                      long long *result) {
    long long half;
    long long square;

    if (exponent == 0) {
        *result = 1;
        return 1;
    }

    if (!fast_power(base, exponent / 2, &half)) {
        return 0;
    }
    if (!checked_multiply(half, half, &square)) {
        return 0;
    }

    if (exponent % 2 == 0) {
        *result = square;
        return 1;
    }
    return checked_multiply(base, square, result);
}

static void matrix_add_subtract(const long long *a, const long long *b,
                                long long *result, int n, int sign) {
    int i;
    int total = n * n;
    for (i = 0; i < total; i++) {
        result[i] = a[i] + sign * b[i];
    }
}

static int strassen_multiply(const long long *a, const long long *b,
                             long long *c, int n) {
    int half;
    int i, j;
    size_t blockSize;
    long long *temporary[17];
    int k;

    if (n == 1) {
        c[0] = a[0] * b[0];
        return 1;
    }

    half = n / 2;
    blockSize = (size_t)half * (size_t)half;
    for (k = 0; k < 17; k++) {
        temporary[k] = (long long *)calloc(blockSize, sizeof(long long));
        if (temporary[k] == NULL) {
            int j;
            for (j = 0; j < k; j++) free(temporary[j]);
            return 0;
        }
    }

    for (i = 0; i < half; i++) {
        for (j = 0; j < half; j++) {
            int p = i * half + j;
            temporary[0][p] = a[i * n + j];
            temporary[1][p] = a[i * n + j + half];
            temporary[2][p] = a[(i + half) * n + j];
            temporary[3][p] = a[(i + half) * n + j + half];
            temporary[4][p] = b[i * n + j];
            temporary[5][p] = b[i * n + j + half];
            temporary[6][p] = b[(i + half) * n + j];
            temporary[7][p] = b[(i + half) * n + j + half];
        }
    }

    matrix_add_subtract(temporary[0], temporary[3], temporary[15], half, 1);
    matrix_add_subtract(temporary[4], temporary[7], temporary[16], half, 1);
    if (!strassen_multiply(temporary[15], temporary[16], temporary[8], half)) goto failure;

    matrix_add_subtract(temporary[2], temporary[3], temporary[15], half, 1);
    if (!strassen_multiply(temporary[15], temporary[4], temporary[9], half)) goto failure;

    matrix_add_subtract(temporary[5], temporary[7], temporary[16], half, -1);
    if (!strassen_multiply(temporary[0], temporary[16], temporary[10], half)) goto failure;

    matrix_add_subtract(temporary[6], temporary[4], temporary[16], half, -1);
    if (!strassen_multiply(temporary[3], temporary[16], temporary[11], half)) goto failure;

    matrix_add_subtract(temporary[0], temporary[1], temporary[15], half, 1);
    if (!strassen_multiply(temporary[15], temporary[7], temporary[12], half)) goto failure;

    matrix_add_subtract(temporary[2], temporary[0], temporary[15], half, -1);
    matrix_add_subtract(temporary[4], temporary[5], temporary[16], half, 1);
    if (!strassen_multiply(temporary[15], temporary[16], temporary[13], half)) goto failure;

    matrix_add_subtract(temporary[1], temporary[3], temporary[15], half, -1);
    matrix_add_subtract(temporary[6], temporary[7], temporary[16], half, 1);
    if (!strassen_multiply(temporary[15], temporary[16], temporary[14], half)) goto failure;

    for (i = 0; i < half; i++) {
        for (j = 0; j < half; j++) {
            int p = i * half + j;
            int top = i * n + j;
            int topRight = i * n + j + half;
            int bottom = (i + half) * n + j;
            int bottomRight = (i + half) * n + j + half;

            c[top] = temporary[8][p] + temporary[11][p] -
                     temporary[12][p] + temporary[14][p];
            c[topRight] = temporary[10][p] + temporary[12][p];
            c[bottom] = temporary[9][p] + temporary[11][p];
            c[bottomRight] = temporary[8][p] - temporary[9][p] +
                             temporary[10][p] + temporary[13][p];
        }
    }

    for (k = 0; k < 17; k++) free(temporary[k]);
    return 1;

failure:
    for (k = 0; k < 17; k++) free(temporary[k]);
    return 0;
}

static void conventional_multiply(const long long *a, const long long *b,
                                  long long *c, int n) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            long long sum = 0;
            for (k = 0; k < n; k++) {
                sum += a[i * n + k] * b[k * n + j];
            }
            c[i * n + j] = sum;
        }
    }
}

static void display_matrix(const long long *matrix, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%12lld", matrix[i * n + j]);
        }
        printf("\n");
    }
}

static void run_min_max(void) {
    int n;
    int i;
    int *values;
    MinMax result;

    printf("\n--- TIM PHAN TU LON NHAT VA NHO NHAT ---\n");
    do {
        read_int_value("Nhap so luong phan tu (1..100000): ", &n);
        if (n < 1 || n > MAX_ARRAY_SIZE) {
            printf("So luong phan tu khong nam trong gioi han cho phep.\n");
        }
    } while (n < 1 || n > MAX_ARRAY_SIZE);

    values = (int *)malloc((size_t)n * sizeof(int));
    if (values == NULL) {
        printf("Khong du bo nho de cap phat mang.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "a[%d] = ", i + 1);
        read_int_value(prompt, &values[i]);
    }

    result = find_min_max(values, 0, n - 1);
    printf("Gia tri nho nhat: %d\n", result.minValue);
    printf("Gia tri lon nhat: %d\n", result.maxValue);
    free(values);
}

static void run_karatsuba(void) {
    char firstText[MAX_BIG_DIGITS + 16];
    char secondText[MAX_BIG_DIGITS + 16];
    BigInt first, second, product;

    printf("\n--- NHAN HAI SO NGUYEN LON BANG KARATSUBA ---\n");
    while (1) {
        if (read_line("Nhap so nguyen khong am thu nhat (toi da 2000 chu so): ",
                      firstText, sizeof(firstText)) &&
            bigint_from_string(firstText, &first)) {
            break;
        }
        printf("Du lieu khong hop le. Chi nhap chu so tu 0 den 9, toi da 2000 chu so.\n");
    }

    while (1) {
        if (read_line("Nhap so nguyen khong am thu hai (toi da 2000 chu so): ",
                      secondText, sizeof(secondText)) &&
            bigint_from_string(secondText, &second)) {
            break;
        }
        printf("Du lieu khong hop le. Chi nhap chu so tu 0 den 9, toi da 2000 chu so.\n");
    }

    product = bigint_multiply_karatsuba(&first, &second);
    printf("Tich hai so la: ");
    bigint_print(&product);
}

static void run_fast_power(void) {
    long long base;
    long long result;
    unsigned long long exponent;

    printf("\n--- TINH LUY THUA NHANH ---\n");
    read_long_long_value("Nhap co so (kieu long long): ", &base);
    read_unsigned_long_long_value("Nhap so mu nguyen khong am: ", &exponent);

    if (fast_power(base, exponent, &result)) {
        printf("Ket qua %lld^%llu = %lld\n", base, exponent, result);
    } else {
        printf("Khong the bieu dien ket qua trong mien gia tri cua kieu long long.\n");
    }
}

static int is_power_of_two(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

static void run_strassen(void) {
    int n;
    int i, j;
    size_t count;
    long long *a;
    long long *b;
    long long *c;
    long long *reference;
    int match = 1;

    printf("\n--- NHAN MA TRAN NHANH BANG STRASSEN ---\n");
    do {
        read_int_value("Nhap cap ma tran vuong (luy thua cua 2, tu 1 den 16): ", &n);
        if (n < 1 || n > MAX_MATRIX_SIZE || !is_power_of_two(n)) {
            printf("Cap ma tran phai la 1, 2, 4, 8 hoac 16.\n");
        }
    } while (n < 1 || n > MAX_MATRIX_SIZE || !is_power_of_two(n));

    count = (size_t)n * (size_t)n;
    a = (long long *)malloc(count * sizeof(long long));
    b = (long long *)malloc(count * sizeof(long long));
    c = (long long *)malloc(count * sizeof(long long));
    reference = (long long *)malloc(count * sizeof(long long));
    if (a == NULL || b == NULL || c == NULL || reference == NULL) {
        printf("Khong du bo nho de tao ma tran.\n");
        free(a);
        free(b);
        free(c);
        free(reference);
        return;
    }

    printf("Nhap cac phan tu ma tran A (moi phan tu trong [-1000, 1000]):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            char prompt[80];
            snprintf(prompt, sizeof(prompt), "A[%d][%d] = ", i + 1, j + 1);
            do {
                read_long_long_value(prompt, &a[i * n + j]);
                if (a[i * n + j] < -MAX_MATRIX_VALUE ||
                    a[i * n + j] > MAX_MATRIX_VALUE) {
                    printf("Gia tri phai nam trong [-1000, 1000].\n");
                }
            } while (a[i * n + j] < -MAX_MATRIX_VALUE ||
                     a[i * n + j] > MAX_MATRIX_VALUE);
        }
    }

    printf("Nhap cac phan tu ma tran B (moi phan tu trong [-1000, 1000]):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            char prompt[80];
            snprintf(prompt, sizeof(prompt), "B[%d][%d] = ", i + 1, j + 1);
            do {
                read_long_long_value(prompt, &b[i * n + j]);
                if (b[i * n + j] < -MAX_MATRIX_VALUE ||
                    b[i * n + j] > MAX_MATRIX_VALUE) {
                    printf("Gia tri phai nam trong [-1000, 1000].\n");
                }
            } while (b[i * n + j] < -MAX_MATRIX_VALUE ||
                     b[i * n + j] > MAX_MATRIX_VALUE);
        }
    }

    if (!strassen_multiply(a, b, c, n)) {
        printf("Khong du bo nho de thuc hien phep nhan Strassen.\n");
    } else {
        conventional_multiply(a, b, reference, n);
        for (i = 0; i < n * n; i++) {
            if (c[i] != reference[i]) {
                match = 0;
                break;
            }
        }

        printf("\nMa tran tich C = A x B (Strassen):\n");
        display_matrix(c, n);
        printf("Doi chieu voi phep nhan thong thuong: %s\n",
               match ? "TRUNG KHOP" : "KHONG TRUNG KHOP");
    }

    free(a);
    free(b);
    free(c);
    free(reference);
}

static void display_menu(void) {
    printf("\n===============================================\n");
    printf(" UNG DUNG PHUONG PHAP CHIA DE TRI\n");
    printf("===============================================\n");
    printf("1. Tim phan tu lon nhat va nho nhat trong day\n");
    printf("2. Nhan hai so nguyen lon (Karatsuba)\n");
    printf("3. Tinh luy thua nhanh\n");
    printf("4. Nhan ma tran nhanh (Strassen)\n");
    printf("0. Thoat chuong trinh\n");
    printf("===============================================\n");
}

int main(void) {
    int choice;

    do {
        display_menu();
        read_int_value("Chon chuc nang: ", &choice);

        switch (choice) {
            case 1:
                run_min_max();
                break;
            case 2:
                run_karatsuba();
                break;
            case 3:
                run_fast_power();
                break;
            case 4:
                run_strassen();
                break;
            case 0:
                printf("Ket thuc chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
    } while (choice != 0);

    return 0;
}
