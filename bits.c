/*
 * CS:APP Data Lab
 *
 * 姓名：郭京涛
 * 学号：25303050235
 *
 * bits.c - Source file with your solutions to the Lab.
 */

#include "bits.h"

// P1
/*
 * signMask - return a mask with only the most significant bit set (0x80000000)
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 2
 */
int signMask(void) {
  return 1 << 31;
}

// P2
/*
 * bitXor - x^y using only ~ and &
 *   Max ops: 8
 */
int bitXor(int x, int y) {
  return ~(x & y) & ~(~x & ~y);
}

// P3
/*
 * negativePart - return -x if x < 0, otherwise return 0
 *   Max ops: 6
 */
int negativePart(int x){
  int m = x >> 31;
  return (m & ~x) + (m & 1);
}

// P4
/*
 * copyByteWithin - copy byte src of x to byte dst, leaving other bytes unchanged
 *   Max ops: 12
 */
int copyByteWithin(int x, int src, int dst) {
  int s = src << 3;
  int d = dst << 3;
  int v = (x >> s) & 255;
  int clear = ~(255 << d);
  return (x & clear) | (v << d);
}

// P5
/*
 * logicalShift - logical right shift
 *   Max ops: 20
 */
int logicalShift(int x, int n) {
  int high = (1 << 31) >> n;
  return (x >> n) & ~(high << 1);
}

// P6
/*
 * swapNibblePairs - swap the low and high 4 bits within each byte
 *   Max ops: 18
 */
int swapNibblePairs(int x) {
  int m = 15;
  m = m | (m << 8);
  m = m | (m << 16);
  return ((x & m) << 4) | ((x >> 4) & m);
}

// P7
/*
 * secondLowestZeroBit - mask of the second least significant 0 bit
 *   Max ops: 8
 */
int secondLowestZeroBit(int x) {
  int t = ~x;
  int low = t & (~t + 1);
  int rest = t ^ low;
  return rest & (~rest + 1);
}

// P8
/*
 * oddParity - 1 when the number of 1s is even, else 0
 *   Max ops: 56
 */
int oddParity(int x) {
  int y = x;
  y = y ^ (y >> 16);
  y = y ^ (y >> 8);
  y = y ^ (y >> 4);
  y = y ^ (y >> 2);
  y = y ^ (y >> 1);
  return !(y & 1);
}

// P9
/*
 * rotateRightBits - rotate x right by n bits
 *   Max ops: 16
 */
int rotateRightBits(int x, int n) {
  int k = n & 31;
  int hi = (x >> k) & ~(((1 << 31) >> k) << 1);
  int lo = x << ((32 + (~k + 1)) & 31);
  return hi | lo;
}

// P10
/*
 * roundEvenPow2 - round x to the nearest multiple of 2^n, ties to even quotient
 *   Max ops: 24
 */
int roundEvenPow2(int x, int n) {
  int p = 1 << n;
  int mask = p + ~0;
  int low = x & mask;
  int base = x >> n;
  int half = p >> 1;
  int odd = base & 1;
  int add = (low + (half + ~0) + odd) >> n;
  return (base + add) << n;
}

// P11
/*
 * midpointTowardFirst - (x+y)/2 exactly; ties choose the neighbour closer to x
 *   Max ops: 32
 */
int midpointTowardFirst(int x, int y) {
  int flo = (x & y) + ((x ^ y) >> 1);
  int nx = ~x;
  int yltx = (((y & nx) | (~(y ^ x) & (y + nx + 1))) >> 31) & 1;
  int odd = (x ^ y) & 1;
  return flo + (odd & yltx);
}

// P12
/*
 * isBetweenEitherOrder - 1 when x is in the interval spanned by a and b
 *   Max ops: 48
 */
int isBetweenEitherOrder(int x, int a, int b) {
  int nb = ~b;
  int ab = ((a & nb) | (~(a ^ b) & (a + nb + 1))) >> 31;
  int mask = ab;
  int lo = (a & mask) | (b & ~mask);
  int hi = (b & mask) | (a & ~mask);
  int nlo = ~lo;
  int l1 = ((x & nlo) | (~(x ^ lo) & (x + nlo + 1))) >> 31;
  int l2 = ((hi & ~x) | (~(hi ^ x) & (hi + ~x + 1))) >> 31;
  return ((l1 | l2) ^ 1) & 1;
}

// P13
/*
 * mul5Sat - x*5 with saturation
 *   Max ops: 30
 */
int mul5Sat(int x) {
  int top = 1 << 31;
  int s = x + x;
  int t = s + x;
  int u = t + x;
  int v = u + x;
  int ovf = ((x ^ s) | (x ^ t) | (x ^ u) | (x ^ v)) >> 31;
  int mn = x >> 31;
  int sat = (mn & top) | (~mn & ~top);
  return v ^ ((v ^ sat) & ovf);
}

// P14
/*
 * classifyAdd3 - 1 if x+y+z > INT_MAX, -1 if < INT_MIN, else 0
 *   Max ops: 52
 */
int classifyAdd3(int x, int y, int z) {
  int s1 = x + y;
  int c1 = ((x & y) | ((x | y) & ~s1)) >> 31;
  int s2 = s1 + z;
  int c2 = ((s1 & z) | ((s1 | z) & ~s2)) >> 31;
  int H = (x >> 31) + (y >> 31) + (z >> 31) + (c1 & 1) + (c2 & 1);
  int posH = ((H >> 31) + 1) & (!!H);
  int negH = ((H + 1) >> 31) & 1;
  int s2neg = (s2 >> 31) & 1;
  int pos = posH | ((!H) & s2neg);
  int neg = negH | ((!(H + 1)) & (s2neg ^ 1));
  return (pos & 1) | (~neg + 1);
}

// P15
/*
 * floatScaleThreeHalves - f * 1.5 with round-to-nearest-even
 *   Max ops: 60
 */
unsigned floatScaleThreeHalves(unsigned uf) {
  unsigned sign = uf & 0x80000000u;
  unsigned exp = (uf >> 23) & 0xFFu;
  unsigned frac = uf & 0x7FFFFFu;
  unsigned m, p, e, lost, q, t;

  if (exp == 0xFFu)
    return uf;
  if (exp == 0 && frac == 0)
    return uf;

  if (exp == 0) {
    m = frac;
    e = 1;
  } else {
    m = frac | 0x800000u;
    e = exp;
  }

  p = m * 3u;

  if (p >= 0x2000000u) {
    lost = p & 3u;
    p >>= 2;
    e += 2;
    if (lost > 2u || (lost == 2u && (p & 1u)))
      p++;
  } else if (p >= 0x1000000u) {
    lost = p & 1u;
    p >>= 1;
    e += 1;
    if (lost && (p & 1u))
      p++;
  }
  if (p == 0x1000000u) {
    p >>= 1;
    e++;
  }

  if (e == 1) {
    q = p >> 1;
    if (p & 1u)
      q += (q & 1u);
    return sign | q;
  }

  t = e - 1;
  if (t >= 255u)
    return sign | 0x7F800000u;
  return sign | (t << 23) | (p & 0x7FFFFFu);
}

// P16
/*
 * floatRoundEven - round to the nearest integer, ties to even
 *   Max ops: 65
 */
unsigned floatRoundEven(unsigned uf) {
  unsigned sign = uf & 0x80000000u;
  unsigned exp = (uf >> 23) & 0xFFu;
  unsigned frac = uf & 0x7FFFFFu;
  unsigned m, shift, q, rem, half, t;
  int k;

  if (exp == 0xFFu)
    return uf;
  if (exp == 0)
    return sign;
  if (exp < 126u)
    return sign;
  if (exp == 126u) {
    if (frac == 0)
      return sign;
    return sign | 0x3F800000u;
  }
  if (exp >= 150u)
    return uf;

  m = frac | 0x800000u;
  shift = 150u - exp;
  q = m >> shift;
  rem = m & ((1u << shift) - 1u);
  half = 1u << (shift - 1u);
  if (rem > half || (rem == half && (q & 1u)))
    q++;
  if (q == 0)
    return sign;

  k = 0;
  t = q;
  while (t > 1u) {
    t >>= 1;
    k++;
  }
  if (k <= 23)
    return sign | ((127 + k) << 23) | ((q << (23 - k)) & 0x7FFFFFu);
  return sign | ((127 + k) << 23);
}

// P17
/*
 * float_i2f - (float) x
 *   Max ops: 40
 */
unsigned float_i2f(int x) {
  unsigned s = 0, u, frac, rem, half;
  int k = 0, sh, e;

  if (x == 0)
    return 0;
  if (x < 0) {
    s = 0x80000000u;
    u = ~x + 1;
  } else {
    u = x;
  }

  while ((u >> k) > 1u)
    k++;

  e = k + 127;
  if (k <= 23) {
    frac = u << (23 - k);
    frac = frac & 0x7FFFFFu;
  } else {
    sh = k - 23;
    frac = u >> sh;
    rem = u & ((1u << sh) - 1u);
    half = 1u << (sh - 1);
    if (rem > half || (rem == half && (frac & 1u))) {
      frac++;
      if (frac == 0x1000000u) {
        frac = 0;
        e++;
      }
    }
    frac = frac & 0x7FFFFFu;
  }
  return s | (e << 23) | frac;
}

// P18
/*
 * bitCount - number of 1s in x
 *   Max ops: 40
 */
int bitCount(int x) {
  int m1 = 0x55 | (0x55 << 8);
  int m2 = 0x33 | (0x33 << 8);
  int m4 = 0x0f | (0x0f << 8);
  m1 = m1 | (m1 << 16);
  m2 = m2 | (m2 << 16);
  m4 = m4 | (m4 << 16);

  x = (x & m1) + ((x >> 1) & m1);
  x = (x & m2) + ((x >> 2) & m2);
  x = (x & m4) + ((x >> 4) & m4);
  x = (x + (x >> 8)) & (0xff | (0xff << 16));
  x = (x + (x >> 16)) & 0x3f;
  return x;
}

// P19
/*
 * bitReverse - reverse the 32 bits of x
 *   Max ops: 34
 */
int bitReverse(int x)
{
  int m1 = 0x55 | (0x55 << 8);
  int m2 = 0x33 | (0x33 << 8);
  int m4 = 0x0f | (0x0f << 8);
  int m8 = 0xff | (0xff << 16);
  int m16 = 0xff | (0xff << 8);
  m1 = m1 | (m1 << 16);
  m2 = m2 | (m2 << 16);
  m4 = m4 | (m4 << 16);

  x = ((x >> 1) & m1) | ((x & m1) << 1);
  x = ((x >> 2) & m2) | ((x & m2) << 2);
  x = ((x >> 4) & m4) | ((x & m4) << 4);
  x = ((x >> 8) & m8) | ((x & m8) << 8);
  x = ((x >> 16) & m16) | (x << 16);
  return x;
}
