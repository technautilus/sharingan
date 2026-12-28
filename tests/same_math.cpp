/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A sine, a logarithm and the like that every computer works out alike, for the sums of the pictures (tests/pictures/).
//
// The libraries of macOS and of Linux round these differently in the last bit now and then, and one such bit lives on
// in the dice and the pictures. A program that has this file uses these in their place. They are series in double
// precision, made only of steps that every computer has to round alike, and rounded to a float at the end. So they are
// as good as those of the system: tests/same_math_test.cpp compares them. They are slower, and not for the watch.
#include <cstdint>
#include <cstring>

namespace {

constexpr double Quarter     = 1.5707963267948966,
                 QuarterRest = 6.123233995736766e-17;  // Pi / 2, and what a double leaves out.
constexpr double Ln2 = 0.6931471805599453, Ln2Rest = 2.3190468138462996e-17;

double two_to(int power)
{
    const uint64_t bits = uint64_t(power + 1023) << 52;
    double value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

int64_t nearest(double x)
{
    return int64_t(x < 0.0 ? x - 0.5 : x + 0.5);
}

// Of an angle up to an eighth of a turn.
double small_sine(double x)
{
    double sum = 0.0;
    for (int n = 17; n >= 3; n -= 2) sum = -x * x / double(n * (n - 1)) * (1.0 + sum);
    return x * (1.0 + sum);
}
double small_cosine(double x)
{
    double sum = 0.0;
    for (int n = 18; n >= 2; n -= 2) sum = -x * x / double(n * (n - 1)) * (1.0 + sum);
    return 1.0 + sum;
}
// The sine of an angle and so many quarter turns.
double sine(double x, int quarters)
{
    if (!(x > -1e9 && x < 1e9)) return x - x;  // Nothing here turns so far: no number, or 0.
    const int64_t whole = nearest(x / Quarter);
    const double rest   = x - double(whole) * Quarter - double(whole) * QuarterRest;
    const int side      = int((whole + quarters) & 3);
    const double value  = side & 1 ? small_cosine(rest) : small_sine(rest);
    return side & 2 ? -value : value;
}

double power_of_e(double x)
{
    if (x != x) return x;
    if (x > 200.0) return two_to(1000);  // Infinite, as a float.
    if (x < -200.0) return 0.0;
    const int64_t whole = nearest(x / Ln2);
    const double rest   = x - double(whole) * Ln2 - double(whole) * Ln2Rest;
    double sum          = 1.0;
    for (int n = 16; n >= 1; --n) sum = 1.0 + rest / n * sum;
    return sum * two_to(int(whole));
}

double logarithm(double x)
{
    if (x != x || x < 0.0) return (x - x) / (x - x);
    if (x == 0.0) return -two_to(1000);
    if (x > 1e300) return x;
    uint64_t bits;
    std::memcpy(&bits, &x, sizeof bits);
    int power = int(bits >> 52) - 1023;
    bits      = (bits & 0xFFFFFFFFFFFFFull) | 1023ull << 52;
    double part;
    std::memcpy(&part, &bits, sizeof part);
    if (part > 1.4142135623730951) part *= 0.5, ++power;
    const double s = (part - 1.0) / (part + 1.0);
    double sum     = 0.0;
    for (int n = 23; n >= 1; n -= 2) sum = sum * s * s + 1.0 / n;
    return power * Ln2 + (2.0 * s * sum + power * Ln2Rest);
}

// Of a slope from 0 to 1. The first step takes a twelfth of a turn away from a steep one.
double arc(double slope)
{
    constexpr double Root3 = 1.7320508075688772, Sixth = 0.5235987755982989;
    const bool steep = slope > 0.2679491924311227;
    const double t   = steep ? (slope * Root3 - 1.0) / (slope + Root3) : slope;
    double sum       = 0.0;
    for (int n = 27; n >= 1; n -= 2) sum = 1.0 / n - t * t * sum;
    return t * sum + (steep ? Sixth : 0.0);
}
double direction(double y, double x)
{
    if (x != x || y != y) return x + y;
    uint64_t sign_x, sign_y;
    std::memcpy(&sign_x, &x, sizeof sign_x), std::memcpy(&sign_y, &y, sizeof sign_y);
    const double ax = x < 0.0 ? -x : x, ay = y < 0.0 ? -y : y;
    double angle = 0.0;
    if (ax > 0.0 || ay > 0.0) angle = ay > ax ? Quarter - arc(ax / ay) : arc(ay / ax);
    if (sign_x >> 63) angle = 2.0 * Quarter - angle;
    return sign_y >> 63 ? -angle : angle;
}

}  // namespace

extern "C" {
float sinf(float x) noexcept
{
    return x == 0.0f ? x : float(sine(double(x), 0));
}
float cosf(float x) noexcept
{
    return float(sine(double(x), 1));
}
float expf(float x) noexcept
{
    return float(power_of_e(double(x)));
}
float exp2f(float x) noexcept
{
    return float(power_of_e(double(x) * Ln2));
}
float logf(float x) noexcept
{
    return float(logarithm(double(x)));
}
float atan2f(float y, float x) noexcept
{
    return float(direction(double(y), double(x)));
}
float hypotf(float x, float y) noexcept
{
    return float(__builtin_sqrt(double(x) * double(x) + double(y) * double(y)));
}
// A compiler asks for both at once where a program needs the two of one angle.
#ifdef __APPLE__
struct Both {
    float sine, cosine;
};
Both __sincosf_stret(float x) noexcept
{
    return {sinf(x), cosf(x)};
}
#else
void sincosf(float x, float* sine, float* cosine) noexcept
{
    *sine = sinf(x), *cosine = cosf(x);
}
#endif
}
