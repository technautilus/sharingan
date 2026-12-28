/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// tests/same_math.cpp against the system, which works out the same in double precision: the float next to it at most.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <limits>

namespace {

double worst = 0.0;  // Steps of a float between ours and the right one.

void near(float ours, double right, const char* what, float x)
{
    if (std::isnan(right)) return assert(std::isnan(ours));
    if (std::isinf(float(right))) return assert(ours == float(right));
    const float close = float(right);
    const float step  = std::nextafterf(std::fabs(close), std::numeric_limits<float>::infinity()) - std::fabs(close);
    const double off  = std::fabs(double(ours) - right) / double(step);
    if (off > 0.51) std::printf("%s of %a: %a and not %a\n", what, double(x), double(ours), right);
    assert(off <= 0.51);  // Half a step is as near as a float can be.
    worst = std::fmax(worst, off);
}

}  // namespace

int main()
{
    volatile float asked;  // So that no compiler works it out by itself.
    for (int i = -400000; i <= 400000; ++i) {
        asked         = float(i) * 0.000251f;
        const float x = asked;
        const double d(x);
        near(sinf(x), std::sin(d), "the sine", x);
        near(cosf(x), std::cos(d), "the cosine", x);
        near(expf(x), std::exp(d), "e to the power", x);
        near(exp2f(x), std::exp2(d), "2 to the power", x);
        near(logf(std::fabs(x)), std::log(std::fabs(d)), "the logarithm", x);
        const float y = float(i % 977) * 0.31f - 150.0f;
        near(atan2f(y, x), std::atan2(double(y), d), "the direction", x);
        near(hypotf(y, x), std::hypot(double(y), d), "the length", x);
    }
    for (const float y : {0.0f, -0.0f, 1.0f, -1.0f})
        for (const float x : {0.0f, -0.0f, 1.0f, -1.0f})
            near(atan2f(y, x), std::atan2(double(y), double(x)), "the direction", x);
    std::printf("every value is the nearest float, or as good: %.3f of a step at most\n", worst);
}
