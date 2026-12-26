#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PHAN_TU 100000
#define MAX_CHU_SO 2000
#define NGUONG_KARATSUBA 32
#define MAX_CAP_MA_TRAN 128

/*
	TIM GIA TRI LON NHAT VA NHO NHAT BANG CHIA DE TRI
*/

typedef struct {
    long long nhoNhat;
    long long lonNhat;
} CapGiaTri;

CapGiaTri timMinMax(long long day[], int trai, int phai) {
    CapGiaTri ketQua, benTrai, benPhai;
    int giua;

    if (trai == phai) {
        ketQua.nhoNhat = day[trai];
        ketQua.lonNhat = day[trai];
        return ketQua;
    }

    if (phai == trai + 1) {
        if (day[trai] < day[phai]) {
            ketQua.nhoNhat = day[trai];
            ketQua.lonNhat = day[phai];
        } else {
            ketQua.nhoNhat = day[phai];
            ketQua.lonNhat = day[trai];
        }
        return ketQua;
    }

    giua = trai + (phai - trai) / 2;
    benTrai = timMinMax(day, trai, giua);
    benPhai = timMinMax(day, giua + 1, phai);

    ketQua.nhoNhat = (benTrai.nhoNhat < benPhai.nhoNhat)
                         ? benTrai.nhoNhat : benPhai.nhoNhat;
    ketQua.lonNhat = (benTrai.lonNhat > benPhai.lonNhat)
                         ? benTrai.lonNhat : benPhai.lonNhat;

    return ketQua;
}

void baiTimMinMax(void) {
    long long *day;
    int n, i;
    CapGiaTri ketQua;

    printf("\n========== TIM LON NHAT VA NHO NHAT =========\n");
    printf("Nhap so phan tu cua day (1..%d): ", MAX_PHAN_TU);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PHAN_TU) {
        printf("So phan tu khong hop le.\n");
        return;
    }

    day = (long long *)malloc((size_t)n * sizeof(long long));
    if (day == NULL) {
        printf("Khong du bo nho de tao day.\n");
        return;
    }

    printf("Nhap %d so nguyen:\n", n);
    for (i = 0; i < n; i++) {
        printf("Phan tu [%d] = ", i + 1);
        if (scanf("%lld", &day[i]) != 1) {
            printf("Du lieu khong hop le.\n");
            free(day);
            return;
        }
    }

    ketQua = timMinMax(day, 0, n - 1);
    printf("\nGia tri nho nhat: %lld\n", ketQua.nhoNhat);
    printf("Gia tri lon nhat: %lld\n", ketQua.lonNhat);
    printf("Do phuc tap thoi gian: O(n).\n");
    printf("Do phuc tap bo nho phu (ngan xep de quy): O(log n).\n");

    free(day);
}

/*
	CAC HAM HO TRO SO NGUYEN LON CHO KARATSUBA
*/

char *saoChepChuoi(const char *s) {
    size_t doDai;
    char *ketQua;

    doDai = strlen(s);
    ketQua = (char *)malloc(doDai + 1);
    if (ketQua == NULL) return NULL;
    memcpy(ketQua, s, doDai + 1);
    return ketQua;
}

char *chuanHoaSoDuong(const char *s) {
    while (s[0] == '0' && s[1] != '\0') s++;
    return saoChepChuoi(s);
}

int laSoNguyenHopLe(const char *s) {
    int i = 0;

    if (s == NULL || s[0] == '\0') return 0;
    if (s[0] == '+' || s[0] == '-') i++;
    if (s[i] == '\0') return 0;

    for (; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    return 1;
}

int soSanhSoDuong(const char *a, const char *b) {
    size_t la = strlen(a), lb = strlen(b);
    int i;

    if (la > lb) return 1;
    if (la < lb) return -1;

    for (i = 0; i < (int)la; i++) {
        if (a[i] > b[i]) return 1;
        if (a[i] < b[i]) return -1;
    }
    return 0;
}

char *congSoDuong(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int i = la - 1, j = lb - 1, nho = 0, dem = 0;
    char *tam, *ketQua;
    int sucChua = (la > lb ? la : lb) + 2;

    tam = (char *)malloc((size_t)sucChua);
    if (tam == NULL) return NULL;

    while (i >= 0 || j >= 0 || nho > 0) {
        int tong = nho;
        if (i >= 0) tong += a[i--] - '0';
        if (j >= 0) tong += b[j--] - '0';
        tam[dem++] = (char)('0' + tong % 10);
        nho = tong / 10;
    }
    tam[dem] = '\0';

    ketQua = (char *)malloc((size_t)dem + 1);
    if (ketQua == NULL) {
        free(tam);
        return NULL;
    }
    for (i = 0; i < dem; i++) ketQua[i] = tam[dem - 1 - i];
    ketQua[dem] = '\0';
    free(tam);
    return ketQua;
}

char *truSoDuong(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int i = la - 1, j = lb - 1, muon = 0, dem = 0;
    char *tam, *ketQua;

    tam = (char *)malloc((size_t)la + 1);
    if (tam == NULL) return NULL;

    while (i >= 0) {
        int hieu = (a[i] - '0') - muon;
        if (j >= 0) hieu -= b[j] - '0';
        muon = 0;
        if (hieu < 0) {
            hieu += 10;
            muon = 1;
        }
        tam[dem++] = (char)('0' + hieu);
        i--;
        j--;
    }
    while (dem > 1 && tam[dem - 1] == '0') dem--;

    ketQua = (char *)malloc((size_t)dem + 1);
    if (ketQua == NULL) {
        free(tam);
        return NULL;
    }
    for (i = 0; i < dem; i++) ketQua[i] = tam[dem - 1 - i];
    ketQua[dem] = '\0';
    free(tam);
    return ketQua;
}

char *dichTraiThapPhan(const char *a, int soLuongSoKhong) {
    size_t la = strlen(a);
    char *ketQua;
    int i;

    if (strcmp(a, "0") == 0) return saoChepChuoi("0");
    ketQua = (char *)malloc(la + (size_t)soLuongSoKhong + 1);
    if (ketQua == NULL) return NULL;
    memcpy(ketQua, a, la);
    for (i = 0; i < soLuongSoKhong; i++) ketQua[la + (size_t)i] = '0';
    ketQua[la + (size_t)soLuongSoKhong] = '\0';
    return ketQua;
}

char *layPhanDau(const char *a, int soChuSoCuoi) {
    int la = (int)strlen(a);
    int dem;
    char *ketQua;

    if (la <= soChuSoCuoi) return saoChepChuoi("0");
    dem = la - soChuSoCuoi;
    ketQua = (char *)malloc((size_t)dem + 1);
    if (ketQua == NULL) return NULL;
    memcpy(ketQua, a, (size_t)dem);
    ketQua[dem] = '\0';
    return ketQua;
}

char *layPhanCuoi(const char *a, int soChuSoCuoi) {
    int la = (int)strlen(a);
    if (la <= soChuSoCuoi) return saoChepChuoi(a);
    return saoChepChuoi(a + la - soChuSoCuoi);
}

char *nhanThongThuong(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int *cacChuSo;
    char *ketQua;
    int i, j, batDau;

    if (strcmp(a, "0") == 0 || strcmp(b, "0") == 0)
        return saoChepChuoi("0");

    cacChuSo = (int *)calloc((size_t)(la + lb), sizeof(int));
    if (cacChuSo == NULL) return NULL;

    for (i = la - 1; i >= 0; i--) {
        int nho = 0;
        for (j = lb - 1; j >= 0; j--) {
            int viTri = i + j + 1;
            int tich = (a[i] - '0') * (b[j] - '0') + cacChuSo[viTri] + nho;
            cacChuSo[viTri] = tich % 10;
            nho = tich / 10;
        }
        cacChuSo[i] += nho;
    }

    batDau = 0;
    while (batDau < la + lb - 1 && cacChuSo[batDau] == 0) batDau++;

    ketQua = (char *)malloc((size_t)(la + lb - batDau) + 1);
    if (ketQua == NULL) {
        free(cacChuSo);
        return NULL;
    }
    for (i = batDau; i < la + lb; i++)
        ketQua[i - batDau] = (char)('0' + cacChuSo[i]);
    ketQua[la + lb - batDau] = '\0';

    free(cacChuSo);
    return ketQua;
}

/*
   Karatsuba:
   a = A*10^m + B; b = C*10^m + D
   z2 = A*C; z0 = B*D
   z1 = (A+B)*(C+D) - z2 - z0
   a*b = z2*10^(2m) + z1*10^m + z0

   Day la dang bien doi tuong duong voi cong thuc 3 phep nhan trong tai lieu.
*/
char *nhanKaratsuba(const char *a, const char *b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int n, m;
    char *A = NULL, *B = NULL, *C = NULL, *D = NULL;
    char *tongAB = NULL, *tongCD = NULL;
    char *z0 = NULL, *z1 = NULL, *z2 = NULL;
    char *tam = NULL, *phanGiua = NULL;
    char *z2Dich = NULL, *giuaDich = NULL, *tongTam = NULL;
    char *ketQua = NULL;

    if (strcmp(a, "0") == 0 || strcmp(b, "0") == 0)
        return saoChepChuoi("0");

    if (la <= NGUONG_KARATSUBA || lb <= NGUONG_KARATSUBA)
        return nhanThongThuong(a, b);

    n = (la > lb) ? la : lb;
    m = n / 2;

    A = layPhanDau(a, m);
    B = layPhanCuoi(a, m);
    C = layPhanDau(b, m);
    D = layPhanCuoi(b, m);
    if (A == NULL || B == NULL || C == NULL || D == NULL) goto loi;

    z0 = nhanKaratsuba(B, D);
    z2 = nhanKaratsuba(A, C);
    tongAB = congSoDuong(A, B);
    tongCD = congSoDuong(C, D);
    if (z0 == NULL || z2 == NULL || tongAB == NULL || tongCD == NULL)
        goto loi;

    z1 = nhanKaratsuba(tongAB, tongCD);
    if (z1 == NULL) goto loi;

    tam = truSoDuong(z1, z2);
    if (tam == NULL) goto loi;
    phanGiua = truSoDuong(tam, z0);
    if (phanGiua == NULL) goto loi;

    z2Dich = dichTraiThapPhan(z2, 2 * m);
    giuaDich = dichTraiThapPhan(phanGiua, m);
    if (z2Dich == NULL || giuaDich == NULL) goto loi;

    tongTam = congSoDuong(z2Dich, giuaDich);
    if (tongTam == NULL) goto loi;
    ketQua = congSoDuong(tongTam, z0);

    free(A); free(B); free(C); free(D);
    free(tongAB); free(tongCD);
    free(z0); free(z1); free(z2);
    free(tam); free(phanGiua);
    free(z2Dich); free(giuaDich); free(tongTam);
    return ketQua;

loi:
    free(A); free(B); free(C); free(D);
    free(tongAB); free(tongCD);
    free(z0); free(z1); free(z2);
    free(tam); free(phanGiua);
    free(z2Dich); free(giuaDich); free(tongTam);
    free(ketQua);
    return NULL;
}

void baiNhanSoLon(void) {
    char nhapA[MAX_CHU_SO + 3];
    char nhapB[MAX_CHU_SO + 3];
    char *a, *b, *ketQua;
    int dauA = 1, dauB = 1, dauKetQua;
    size_t doDai;

    printf("\n============== NHAN SO NGUYEN LON ==============\n");
    printf("Nhap so nguyen A (toi da %d chu so): ", MAX_CHU_SO);
    if (scanf("%2002s", nhapA) != 1 || !laSoNguyenHopLe(nhapA)) {
        printf("So A khong hop le.\n");
        return;
    }
    printf("Nhap so nguyen B (toi da %d chu so): ", MAX_CHU_SO);
    if (scanf("%2002s", nhapB) != 1 || !laSoNguyenHopLe(nhapB)) {
        printf("So B khong hop le.\n");
        return;
    }

    if (nhapA[0] == '-') {
        dauA = -1;
        memmove(nhapA, nhapA + 1, strlen(nhapA));
    } else if (nhapA[0] == '+') {
        memmove(nhapA, nhapA + 1, strlen(nhapA));
    }
    if (nhapB[0] == '-') {
        dauB = -1;
        memmove(nhapB, nhapB + 1, strlen(nhapB));
    } else if (nhapB[0] == '+') {
        memmove(nhapB, nhapB + 1, strlen(nhapB));
    }

    doDai = strlen(nhapA);
    if (doDai > MAX_CHU_SO) {
        printf("So A vuot qua gioi han chu so.\n");
        return;
    }
    doDai = strlen(nhapB);
    if (doDai > MAX_CHU_SO) {
        printf("So B vuot qua gioi han chu so.\n");
        return;
    }

    a = chuanHoaSoDuong(nhapA);
    b = chuanHoaSoDuong(nhapB);
    if (a == NULL || b == NULL) {
        printf("Khong du bo nho.\n");
        free(a); free(b);
        return;
    }

    if (strcmp(a, "0") == 0 || strcmp(b, "0") == 0)
        dauKetQua = 1;
    else
        dauKetQua = dauA * dauB;

    ketQua = nhanKaratsuba(a, b);
    if (ketQua == NULL) {
        printf("Khong du bo nho de tinh ket qua.\n");
        free(a); free(b);
        return;
    }

    printf("\nKet qua A * B = %s%s\n",
           (dauKetQua < 0 && strcmp(ketQua, "0") != 0) ? "-" : "",
           ketQua);
    printf("Thuat toan: Karatsuba (3 phep nhan de quy).\n");
    printf("Do phuc tap ly thuyet: O(n^log2(3)) xap xi O(n^1.585).\n");

    free(a);
    free(b);
    free(ketQua);
}

/* 
	TINH LUY THUA NHANH BANG CHIA DE TRI 
*/

long double luyThuaNhanh(long double coSo, unsigned long long soMu) {
    long double nua;


    if (soMu == 0) return 1.0L;

    nua = luyThuaNhanh(coSo, soMu / 2);
    nua = nua * nua;

    if (soMu % 2ULL != 0ULL) nua *= coSo;

    return nua;
}

void baiLuyThua(void) {
    long double coSo, ketQua;
    long long soMuNhap;
    unsigned long long soMu;
    int muAm = 0;

    printf("\n================ LUY THUA NHANH ================\n");
    printf("Nhap co so a: ");
    if (scanf("%Lf", &coSo) != 1) {
        printf("Co so khong hop le.\n");
        return;
    }
    printf("Nhap so mu n (so nguyen trong mien long long): ");
    if (scanf("%lld", &soMuNhap) != 1) {
        printf("So mu khong hop le.\n");
        return;
    }

    if (soMuNhap < 0) {
        muAm = 1;
        /* Cach doi sang so khong dau nay tranh tran khi so mu la LLONG_MIN. */
        soMu = (unsigned long long)(-(soMuNhap + 1)) + 1ULL;
    } else {
        soMu = (unsigned long long)soMuNhap;
    }

    if (muAm && coSo == 0.0L) {
        printf("Khong the tinh 0 mu so am.\n");
        return;
    }

    ketQua = luyThuaNhanh(coSo, soMu);
    if (muAm) ketQua = 1.0L / ketQua;

    printf("Ket qua a^n = %.12Lf\n", ketQua);
    printf("Do phuc tap thoi gian: O(log |n|).\n");
    printf("Luu y: 0^0 duoc quy uoc bang 1 trong chuong trinh.\n");
}

/*
	NHAN MA TRAN STRASSEN
   Ma tran duoc luu bang mang mot chieu theo thu tu dong.
*/

void chepMaTranCon(const long double *nguon, int kichThuoc,
                   int dongBatDau, int cotBatDau,
                   long double *dich, int nua) {
    int i, j;
    for (i = 0; i < nua; i++) {
        for (j = 0; j < nua; j++) {
            dich[i * nua + j] =
                nguon[(i + dongBatDau) * kichThuoc + (j + cotBatDau)];
        }
    }
}

void congMaTran(const long double *a, const long double *b,
                long double *ketQua, int n) {
    int i;
    for (i = 0; i < n * n; i++) ketQua[i] = a[i] + b[i];
}

void truMaTran(const long double *a, const long double *b,
               long double *ketQua, int n) {
    int i;
    for (i = 0; i < n * n; i++) ketQua[i] = a[i] - b[i];
}

/*
   Thuat toan Strassen cho hai ma tran vuong kich thuoc n = 2^k.
   Neu khong cap phat duoc bo nho, ham tra ve 0.
*/
int nhanStrassen(const long double *A, const long double *B,
                 long double *C, int n) {
    int nua, i, j;
    long double *vung[17];
    long double *A11, *A12, *A21, *A22;
    long double *B11, *B12, *B21, *B22;
    long double *M1, *M2, *M3, *M4, *M5, *M6, *M7;
    long double *tam1, *tam2;
    size_t soPhanTu;

    if (n == 1) {
        C[0] = A[0] * B[0];
        return 1;
    }

    nua = n / 2;
    soPhanTu = (size_t)nua * (size_t)nua;

    for (i = 0; i < 17; i++) {
        vung[i] = (long double *)malloc(soPhanTu * sizeof(long double));
        if (vung[i] == NULL) {
            int j;
            for (j = 0; j < i; j++) free(vung[j]);
            return 0;
        }
    }

    A11 = vung[0]; A12 = vung[1]; A21 = vung[2]; A22 = vung[3];
    B11 = vung[4]; B12 = vung[5]; B21 = vung[6]; B22 = vung[7];
    M1 = vung[8]; M2 = vung[9]; M3 = vung[10]; M4 = vung[11];
    M5 = vung[12]; M6 = vung[13]; M7 = vung[14];
    tam1 = vung[15]; tam2 = vung[16];

    chepMaTranCon(A, n, 0, 0, A11, nua);
    chepMaTranCon(A, n, 0, nua, A12, nua);
    chepMaTranCon(A, n, nua, 0, A21, nua);
    chepMaTranCon(A, n, nua, nua, A22, nua);
    chepMaTranCon(B, n, 0, 0, B11, nua);
    chepMaTranCon(B, n, 0, nua, B12, nua);
    chepMaTranCon(B, n, nua, 0, B21, nua);
    chepMaTranCon(B, n, nua, nua, B22, nua);

    /* M1 = (A11 + A22) * (B11 + B22) */
    congMaTran(A11, A22, tam1, nua);
    congMaTran(B11, B22, tam2, nua);
    if (!nhanStrassen(tam1, tam2, M1, nua)) goto loi;

    /* M2 = (A21 + A22) * B11 */
    congMaTran(A21, A22, tam1, nua);
    memcpy(tam2, B11, soPhanTu * sizeof(long double));
    if (!nhanStrassen(tam1, tam2, M2, nua)) goto loi;

    /* M3 = A11 * (B12 - B22) */
    memcpy(tam1, A11, soPhanTu * sizeof(long double));
    truMaTran(B12, B22, tam2, nua);
    if (!nhanStrassen(tam1, tam2, M3, nua)) goto loi;

    /* M4 = A22 * (B21 - B11) */
    memcpy(tam1, A22, soPhanTu * sizeof(long double));
    truMaTran(B21, B11, tam2, nua);
    if (!nhanStrassen(tam1, tam2, M4, nua)) goto loi;

    /* M5 = (A11 + A12) * B22 */
    congMaTran(A11, A12, tam1, nua);
    memcpy(tam2, B22, soPhanTu * sizeof(long double));
    if (!nhanStrassen(tam1, tam2, M5, nua)) goto loi;

    /* M6 = (A21 - A11) * (B11 + B12) */
    truMaTran(A21, A11, tam1, nua);
    congMaTran(B11, B12, tam2, nua);
    if (!nhanStrassen(tam1, tam2, M6, nua)) goto loi;

    /* M7 = (A12 - A22) * (B21 + B22) */
    truMaTran(A12, A22, tam1, nua);
    congMaTran(B21, B22, tam2, nua);
    if (!nhanStrassen(tam1, tam2, M7, nua)) goto loi;

    /* Tong hop bon ma tran con cua C tu bay tich trung gian. */
    for (i = 0; i < nua; i++) {
        for (j = 0; j < nua; j++) {
            int viTri = i * nua + j;
            C[i * n + j] = M1[viTri] + M4[viTri] - M5[viTri] + M7[viTri];
            C[i * n + (j + nua)] = M3[viTri] + M5[viTri];
            C[(i + nua) * n + j] = M2[viTri] + M4[viTri];
            C[(i + nua) * n + (j + nua)] =
                M1[viTri] - M2[viTri] + M3[viTri] + M6[viTri];
        }
    }

    for (i = 0; i < 17; i++) free(vung[i]);
    return 1;

loi:
    for (i = 0; i < 17; i++) free(vung[i]);
    return 0;
}

void baiNhanMaTranStrassen(void) {
    long double *A, *B, *C;
    int n, nMoRong = 1;
    int i, j;
    size_t soPhanTu;

    printf("\n=============== NHAN MA TRAN STRASSEN ===============\n");
    printf("Nhap cap ma tran vuong n (1..%d): ", MAX_CAP_MA_TRAN);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_CAP_MA_TRAN) {
        printf("Cap ma tran khong hop le.\n");
        return;
    }

    while (nMoRong < n) nMoRong *= 2;
    soPhanTu = (size_t)nMoRong * (size_t)nMoRong;

    A = (long double *)calloc(soPhanTu, sizeof(long double));
    B = (long double *)calloc(soPhanTu, sizeof(long double));
    C = (long double *)calloc(soPhanTu, sizeof(long double));
    if (A == NULL || B == NULL || C == NULL) {
        printf("Khong du bo nho de tao cac ma tran.\n");
        free(A); free(B); free(C);
        return;
    }

    printf("Nhap ma tran A (%d x %d):\n", n, n);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("A[%d][%d] = ", i + 1, j + 1);
            if (scanf("%Lf", &A[i * nMoRong + j]) != 1) {
                printf("Du lieu ma tran A khong hop le.\n");
                free(A); free(B); free(C);
                return;
            }
        }
    }

    printf("Nhap ma tran B (%d x %d):\n", n, n);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("B[%d][%d] = ", i + 1, j + 1);
            if (scanf("%Lf", &B[i * nMoRong + j]) != 1) {
                printf("Du lieu ma tran B khong hop le.\n");
                free(A); free(B); free(C);
                return;
            }
        }
    }

    if (!nhanStrassen(A, B, C, nMoRong)) {
        printf("Khong du bo nho de thuc hien Strassen.\n");
        free(A); free(B); free(C);
        return;
    }

    printf("\nMa tran tich C = A * B:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%12.2Lf", C[i * nMoRong + j]);
        }
        printf("\n");
    }

    printf("\nKich thuoc xu ly noi bo: %d x %d", nMoRong, nMoRong);
    if (nMoRong != n)
        printf(" (da them dong/cot 0 de mo rong ma tran)");
    printf(".\n");
    printf("Do phuc tap thoi gian ly thuyet: O(n^log2(7)) xap xi O(n^2.807).\n");

    free(A);
    free(B);
    free(C);
}


int main(void) {
    int luaChon;

    do {
        printf("\n====================================================\n");
        printf("       UNG DUNG PHUONG PHAP CHIA DE TRI\n");
        printf("====================================================\n");
        printf("1. Tim phan tu lon nhat va nho nhat trong day\n");
        printf("2. Nhan hai so nguyen lon (Karatsuba)\n");
        printf("3. Tinh luy thua nhanh\n");
        printf("4. Nhan ma tran nhanh (Strassen)\n");
        printf("0. Thoat chuong trinh\n");
        printf("----------------------------------------------------\n");
        printf("Nhap lua chon cua ban: ");

        if (scanf("%d", &luaChon) != 1) {
            int kyTu;
            printf("Lua chon khong hop le. Vui long chay lai chuong trinh.\n");
            while ((kyTu = getchar()) != '\n' && kyTu != EOF) { }
            break;
        }

        switch (luaChon) {
            case 1:
                baiTimMinMax();
                break;
            case 2:
                baiNhanSoLon();
                break;
            case 3:
                baiLuyThua();
                break;
            case 4:
                baiNhanMaTranStrassen();
                break;
            case 0:
                printf("Da ket thuc chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong ton tai. Vui long chon lai.\n");
        }
    } while (luaChon != 0);

    return 0;
}
