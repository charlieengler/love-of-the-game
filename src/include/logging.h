#ifndef LOGGING_H
#define LOGGING_H

#include <stdio.h>

#define DEBUG

extern int suppress;

#define suppress_debug() suppress = 1
#define unsuppress_debug() suppress = 0

#if defined(DEBUG)
#define printd(...)                                                                                                                                                                                    \
    if (!suppress) {                                                                                                                                                                                   \
        printf("%s->%s[%d]: ", __FILE__, __func__, __LINE__);                                                                                                                                          \
        printf(__VA_ARGS__);                                                                                                                                                                           \
    }

#else
#define printd(...) asm("nop")
#endif

#endif // LOGGING_H
