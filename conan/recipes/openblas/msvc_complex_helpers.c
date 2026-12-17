/* The _MSC_VER branches of the complex helpers that each file of OpenBLAS's
 * f2c-translated LAPACK (lapack-netlib/SRC and INSTALL) defines, as fixed by
 * OpenBLAS PR 6286 (https://github.com/OpenMathLib/OpenBLAS/pull/6286, merged
 * on 2026-11-27, after 0.3.34).  conanfile.py puts each block in place of the
 * MSVC branch of the same helper in every file.  A block starts after a line
 * "//// <helper>" and runs to the next such line. */
//// cpow_ui
#ifdef _MSC_VER
static _Fcomplex cpow_ui(_Fcomplex x, integer n) {
	_Fcomplex pow={1.0,0.0}; unsigned long long u;
	if(n != 0) {
		if(n < 0) { /* scaled complex reciprocal, avoids overflow/underflow */
			float r, den;
			if (fabsf(x._Val[0]) >= fabsf(x._Val[1])) {
				r = x._Val[1] / x._Val[0]; den = x._Val[0] + x._Val[1] * r;
				x = _FCbuild(1 / den, -r / den);
			} else {
				r = x._Val[0] / x._Val[1]; den = x._Val[1] + x._Val[0] * r;
				x = _FCbuild(r / den, -1 / den);
			}
			u = 0ULL - (unsigned long long)n;
		} else u = (unsigned long long)n;
		for(; ; ) {
			if(u & 01) pow = _FCmulcc(pow, x);
			if(u >>= 1) x = _FCmulcc(x, x);
			else break;
		}
	}
	return pow;
}
#else
//// zpow_ui
#ifdef _MSC_VER
static _Dcomplex zpow_ui(_Dcomplex x, integer n) {
	_Dcomplex pow={1.0,0.0}; unsigned long long u;
	if(n != 0) {
		if(n < 0) { /* scaled complex reciprocal, avoids overflow/underflow */
			double r, den;
			if (fabs(x._Val[0]) >= fabs(x._Val[1])) {
				r = x._Val[1] / x._Val[0]; den = x._Val[0] + x._Val[1] * r;
				x = _Cbuild(1 / den, -r / den);
			} else {
				r = x._Val[0] / x._Val[1]; den = x._Val[1] + x._Val[0] * r;
				x = _Cbuild(r / den, -1 / den);
			}
			u = 0ULL - (unsigned long long)n;
		} else u = (unsigned long long)n;
		for(; ; ) {
			if(u & 01) pow = _Cmulcc(pow, x);
			if(u >>= 1) x = _Cmulcc(x, x);
			else break;
		}
	}
	return pow;
}
#else
//// cdotc_
static inline void cdotc_(complex *z, integer *n_, complex *x, integer *incx_, complex *y, integer *incy_) {
	integer n = *n_, incx = *incx_, incy = *incy_, i;
#ifdef _MSC_VER
	_Fcomplex zdotc = {0.0, 0.0};
	if (incx == 1 && incy == 1) {
		for (i=0;i<n;i++) { /* zdotc = zdotc + dconjg(x(i))* y(i) */
			zdotc._Val[0] += Cf(&x[i])._Val[0] * Cf(&y[i])._Val[0]
				+ Cf(&x[i])._Val[1] * Cf(&y[i])._Val[1];
			zdotc._Val[1] += Cf(&x[i])._Val[0] * Cf(&y[i])._Val[1]
				- Cf(&x[i])._Val[1] * Cf(&y[i])._Val[0];
		}
	} else {
		for (i=0;i<n;i++) { /* zdotc = zdotc + dconjg(x(i))* y(i) */
			zdotc._Val[0] += Cf(&x[i*incx])._Val[0] * Cf(&y[i*incy])._Val[0]
				+ Cf(&x[i*incx])._Val[1] * Cf(&y[i*incy])._Val[1];
			zdotc._Val[1] += Cf(&x[i*incx])._Val[0] * Cf(&y[i*incy])._Val[1]
				- Cf(&x[i*incx])._Val[1] * Cf(&y[i*incy])._Val[0];
		}
	}
	pCf(z) = zdotc;
}
#else
//// zdotc_
static inline void zdotc_(doublecomplex *z, integer *n_, doublecomplex *x, integer *incx_, doublecomplex *y, integer *incy_) {
	integer n = *n_, incx = *incx_, incy = *incy_, i;
#ifdef _MSC_VER
	_Dcomplex zdotc = {0.0, 0.0};
	if (incx == 1 && incy == 1) {
		for (i=0;i<n;i++) { /* zdotc = zdotc + dconjg(x(i))* y(i) */
			zdotc._Val[0] += Cd(&x[i])._Val[0] * Cd(&y[i])._Val[0]
				+ Cd(&x[i])._Val[1] * Cd(&y[i])._Val[1];
			zdotc._Val[1] += Cd(&x[i])._Val[0] * Cd(&y[i])._Val[1]
				- Cd(&x[i])._Val[1] * Cd(&y[i])._Val[0];
		}
	} else {
		for (i=0;i<n;i++) { /* zdotc = zdotc + dconjg(x(i))* y(i) */
			zdotc._Val[0] += Cd(&x[i*incx])._Val[0] * Cd(&y[i*incy])._Val[0]
				+ Cd(&x[i*incx])._Val[1] * Cd(&y[i*incy])._Val[1];
			zdotc._Val[1] += Cd(&x[i*incx])._Val[0] * Cd(&y[i*incy])._Val[1]
				- Cd(&x[i*incx])._Val[1] * Cd(&y[i*incy])._Val[0];
		}
	}
	pCd(z) = zdotc;
}
#else
//// cdotu_
static inline void cdotu_(complex *z, integer *n_, complex *x, integer *incx_, complex *y, integer *incy_) {
	integer n = *n_, incx = *incx_, incy = *incy_, i;
#ifdef _MSC_VER
	_Fcomplex zdotc = {0.0, 0.0};
	if (incx == 1 && incy == 1) {
		for (i=0;i<n;i++) { /* zdotc = zdotc + x(i)* y(i) */
			zdotc._Val[0] += Cf(&x[i])._Val[0] * Cf(&y[i])._Val[0]
				- Cf(&x[i])._Val[1] * Cf(&y[i])._Val[1];
			zdotc._Val[1] += Cf(&x[i])._Val[0] * Cf(&y[i])._Val[1]
				+ Cf(&x[i])._Val[1] * Cf(&y[i])._Val[0];
		}
	} else {
		for (i=0;i<n;i++) { /* zdotc = zdotc + x(i)* y(i) */
			zdotc._Val[0] += Cf(&x[i*incx])._Val[0] * Cf(&y[i*incy])._Val[0]
				- Cf(&x[i*incx])._Val[1] * Cf(&y[i*incy])._Val[1];
			zdotc._Val[1] += Cf(&x[i*incx])._Val[0] * Cf(&y[i*incy])._Val[1]
				+ Cf(&x[i*incx])._Val[1] * Cf(&y[i*incy])._Val[0];
		}
	}
	pCf(z) = zdotc;
}
#else
//// zdotu_
static inline void zdotu_(doublecomplex *z, integer *n_, doublecomplex *x, integer *incx_, doublecomplex *y, integer *incy_) {
	integer n = *n_, incx = *incx_, incy = *incy_, i;
#ifdef _MSC_VER
	_Dcomplex zdotc = {0.0, 0.0};
	if (incx == 1 && incy == 1) {
		for (i=0;i<n;i++) { /* zdotc = zdotc + x(i)* y(i) */
			zdotc._Val[0] += Cd(&x[i])._Val[0] * Cd(&y[i])._Val[0]
				- Cd(&x[i])._Val[1] * Cd(&y[i])._Val[1];
			zdotc._Val[1] += Cd(&x[i])._Val[0] * Cd(&y[i])._Val[1]
				+ Cd(&x[i])._Val[1] * Cd(&y[i])._Val[0];
		}
	} else {
		for (i=0;i<n;i++) { /* zdotc = zdotc + x(i)* y(i) */
			zdotc._Val[0] += Cd(&x[i*incx])._Val[0] * Cd(&y[i*incy])._Val[0]
				- Cd(&x[i*incx])._Val[1] * Cd(&y[i*incy])._Val[1];
			zdotc._Val[1] += Cd(&x[i*incx])._Val[0] * Cd(&y[i*incy])._Val[1]
				+ Cd(&x[i*incx])._Val[1] * Cd(&y[i*incy])._Val[0];
		}
	}
	pCd(z) = zdotc;
}
#else
