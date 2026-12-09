// SPDX-License-Identifier: GPL-3.0-only
// Minimal test helpers (no external test framework).
#pragma once

#include <cmath>
#include <cstdio>
#include <cstdlib>

inline int g_failures = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, \
                         #cond);                                                 \
            ++g_failures;                                                        \
        }                                                                        \
    } while (0)

#define CHECK_NEAR(a, b, tol)                                                       \
    do {                                                                            \
        const double va_ = (a), vb_ = (b);                                          \
        if (!(std::fabs(va_ - vb_) <= (tol))) {                                     \
            std::fprintf(stderr, "%s:%d: CHECK_NEAR failed: %s=%g, %s=%g (tol %g)\n", \
                         __FILE__, __LINE__, #a, va_, #b, vb_, double(tol));        \
            ++g_failures;                                                           \
        }                                                                           \
    } while (0)

inline int testResult(const char *name)
{
    if (g_failures == 0) {
        std::printf("%s: OK\n", name);
        return EXIT_SUCCESS;
    }
    std::printf("%s: %d failure(s)\n", name, g_failures);
    return EXIT_FAILURE;
}
