// SPDX-License-Identifier: GPL-2.0
/*
 * Software 64-bit integer divide/modulo runtime helpers for Mahoraga-64.
 */

static unsigned long udivmod64(unsigned long n, unsigned long d,
			       unsigned long *rem)
{
	unsigned long q = 0, r = 0;
	int i;

	if (d == 0) {
		if (rem)
			*rem = n;
		return ~0UL;
	}
	for (i = 63; i >= 0; i--) {
		r = (r << 1) | ((n >> i) & 1UL);
		if (r >= d) {
			r -= d;
			q |= 1UL << i;
		}
	}
	if (rem)
		*rem = r;
	return q;
}

unsigned long __udivdi3(unsigned long n, unsigned long d)
{
	return udivmod64(n, d, 0);
}

unsigned long __umoddi3(unsigned long n, unsigned long d)
{
	unsigned long r = 0;
	udivmod64(n, d, &r);
	return r;
}

long __divdi3(long n, long d)
{
	int neg = 0;
	unsigned long un = (unsigned long)n;
	unsigned long ud = (unsigned long)d;
	unsigned long q;

	if (n < 0) {
		un = 0UL - un;
		neg ^= 1;
	}
	if (d < 0) {
		ud = 0UL - ud;
		neg ^= 1;
	}
	q = udivmod64(un, ud, 0);
	return neg ? -(long)q : (long)q;
}

long __moddi3(long n, long d)
{
	int neg = (n < 0);
	unsigned long un = neg ? (0UL - (unsigned long)n) : (unsigned long)n;
	unsigned long ud = (d < 0) ? (0UL - (unsigned long)d) : (unsigned long)d;
	unsigned long r = 0;

	udivmod64(un, ud, &r);
	return neg ? -(long)r : (long)r;
}
