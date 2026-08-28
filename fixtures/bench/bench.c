#include <stdint.h>
#include <math.h>

double f0(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 1.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f1(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 2.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f2(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 3.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f3(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 4.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f4(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 5.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f5(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 6.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f6(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 7.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f7(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 8.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f8(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 9.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f9(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 10.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f10(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 11.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f11(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 12.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f12(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 13.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f13(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 14.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f14(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 15.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f15(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 16.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f16(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 17.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f17(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 18.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f18(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 19.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f19(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 20.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f20(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 21.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f21(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 22.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f22(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 23.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f23(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 24.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f24(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 25.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f25(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 26.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f26(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 27.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f27(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 28.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f28(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 29.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f29(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 30.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f30(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 31.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f31(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 32.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f32(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 33.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f33(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 34.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f34(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 35.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f35(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 36.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f36(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 37.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f37(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 38.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f38(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 39.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f39(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 40.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f40(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 41.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f41(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 42.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f42(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 43.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f43(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 44.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f44(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 45.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f45(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 46.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f46(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 47.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f47(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 48.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f48(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 49.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f49(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 50.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f50(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 51.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f51(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 52.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f52(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 53.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f53(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 54.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f54(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 55.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f55(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 56.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f56(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 57.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f57(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 58.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f58(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 59.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f59(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 60.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f60(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 61.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f61(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 62.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f62(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 63.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f63(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 64.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f64(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 65.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f65(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 66.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f66(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 67.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f67(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 68.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f68(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 69.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f69(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 70.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f70(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 71.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f71(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 72.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f72(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 73.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f73(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 74.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f74(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 75.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f75(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 76.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f76(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 77.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f77(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 78.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f78(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 79.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f79(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 80.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f80(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 81.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f81(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 82.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f82(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 83.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f83(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 84.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f84(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 85.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f85(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 86.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f86(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 87.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f87(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 88.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f88(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 89.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f89(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 90.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f90(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 91.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f91(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 92.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f92(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 93.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f93(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 94.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f94(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 95.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f95(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 96.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f96(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 97.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f97(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 98.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f98(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 99.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f99(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 100.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f100(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 101.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f101(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 102.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f102(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 103.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f103(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 104.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f104(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 105.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f105(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 106.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f106(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 107.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f107(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 108.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f108(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 109.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f109(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 110.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f110(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 111.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f111(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 112.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f112(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 113.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f113(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 114.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f114(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 115.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f115(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 116.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f116(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 117.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f117(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 118.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f118(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 119.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f119(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 120.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f120(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 121.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f121(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 122.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f122(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 123.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f123(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 124.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f124(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 125.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f125(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 126.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f126(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 127.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f127(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 128.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f128(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 129.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f129(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 130.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f130(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 131.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f131(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 132.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f132(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 133.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f133(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 134.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f134(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 135.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f135(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 136.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f136(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 137.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f137(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 138.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f138(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 139.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f139(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 140.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f140(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 141.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f141(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 142.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f142(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 143.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f143(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 144.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f144(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 145.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f145(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 146.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f146(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 147.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f147(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 148.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f148(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 149.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f149(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 150.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f150(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 151.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f151(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 152.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f152(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 153.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f153(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 154.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f154(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 155.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f155(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 156.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f156(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 157.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f157(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 158.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f158(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 159.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f159(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 160.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f160(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 161.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f161(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 162.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f162(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 163.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f163(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 164.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f164(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 165.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f165(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 166.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f166(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 167.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f167(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 168.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f168(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 169.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f169(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 170.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f170(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 171.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f171(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 172.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f172(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 173.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f173(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 174.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f174(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 175.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f175(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 176.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f176(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 177.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f177(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 178.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f178(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 179.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f179(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 180.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f180(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 181.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f181(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 182.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f182(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 183.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f183(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 184.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f184(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 185.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f185(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 186.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f186(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 187.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f187(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 188.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f188(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 189.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f189(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 190.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f190(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 191.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f191(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 192.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f192(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 193.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f193(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 194.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f194(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 195.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f195(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 196.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f196(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 197.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f197(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 198.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f198(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 199.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f199(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 200.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f200(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 201.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f201(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 202.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f202(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 203.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f203(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 204.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f204(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 205.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f205(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 206.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f206(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 207.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f207(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 208.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f208(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 209.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f209(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 210.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f210(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 211.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f211(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 212.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f212(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 213.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f213(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 214.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f214(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 215.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f215(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 216.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f216(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 217.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f217(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 218.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f218(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 219.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f219(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 220.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f220(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 221.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f221(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 222.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f222(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 223.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f223(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 224.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f224(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 225.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f225(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 226.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f226(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 227.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f227(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 228.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f228(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 229.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f229(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 230.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f230(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 231.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f231(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 232.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f232(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 233.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f233(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 234.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f234(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 235.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f235(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 236.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f236(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 237.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f237(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 238.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f238(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 239.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f239(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 240.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f240(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 241.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f241(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 242.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f242(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 243.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f243(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 244.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f244(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 245.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f245(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 246.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f246(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 247.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f247(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 248.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f248(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 249.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f249(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 250.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f250(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 251.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f251(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 252.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f252(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 253.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f253(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 254.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f254(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 255.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f255(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 256.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f256(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 257.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f257(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 258.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f258(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 259.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f259(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 260.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f260(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 261.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f261(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 262.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f262(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 263.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f263(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 264.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f264(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 265.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f265(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 266.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f266(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 267.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f267(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 268.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f268(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 269.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f269(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 270.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f270(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 271.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f271(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 272.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f272(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 273.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f273(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 274.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f274(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 275.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f275(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 276.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f276(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 277.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f277(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 278.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f278(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 279.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f279(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 280.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f280(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 281.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f281(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 282.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f282(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 283.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f283(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 284.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f284(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 285.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f285(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 286.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f286(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 287.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f287(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 288.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f288(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 289.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f289(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 290.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f290(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 291.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f291(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 292.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f292(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 293.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f293(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 294.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f294(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 295.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f295(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 296.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f296(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 297.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f297(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 298.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f298(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 299.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f299(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 300.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f300(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 301.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f301(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 302.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f302(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 303.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f303(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 304.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f304(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 305.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f305(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 306.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f306(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 307.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f307(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 308.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f308(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 309.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f309(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 310.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f310(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 311.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f311(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 312.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f312(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 313.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f313(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 314.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f314(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 315.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f315(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 316.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f316(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 317.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f317(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 318.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f318(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 319.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f319(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 320.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f320(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 321.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f321(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 322.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f322(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 323.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f323(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 324.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f324(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 325.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f325(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 326.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f326(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 327.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f327(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 328.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f328(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 329.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f329(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 330.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f330(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 331.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f331(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 332.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f332(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 333.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f333(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 334.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f334(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 335.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f335(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 336.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f336(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 337.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f337(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 338.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f338(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 339.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f339(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 340.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f340(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 341.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f341(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 342.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f342(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 343.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f343(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 344.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f344(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 345.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f345(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 346.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f346(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 347.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f347(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 348.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f348(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 349.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f349(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 350.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f350(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 351.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f351(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 352.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f352(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 353.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f353(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 354.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f354(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 355.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f355(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 356.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f356(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 357.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f357(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 358.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f358(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 359.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f359(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 360.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f360(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 361.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f361(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 362.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f362(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 363.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f363(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 364.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f364(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 365.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f365(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 366.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f366(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 367.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f367(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 368.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f368(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 369.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f369(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 370.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f370(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 371.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f371(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 372.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f372(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 373.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f373(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 374.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f374(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 375.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f375(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 376.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f376(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 377.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f377(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 378.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f378(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 379.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f379(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 380.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f380(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 381.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f381(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 382.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f382(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 383.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f383(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 384.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f384(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 385.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f385(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 386.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f386(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 387.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f387(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 388.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f388(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 389.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f389(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 390.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f390(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 391.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f391(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 392.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f392(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 393.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f393(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 394.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f394(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 395.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f395(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 396.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f396(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 397.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f397(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 398.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f398(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 399.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
double f399(double *a, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        double t = a[j] * 400.0 + 1.0;
        s += t*t/(1.0+fabs(t)) - sqrt(fabs(t)) + sin(t)*cos(t);
    }
    return s;
}
int main(void){return 0;}
