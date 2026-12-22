#ifndef DEBUG_PRINTF_H
#define DEBUG_PRINTF_H

#ifdef DEBUG
#include <stdio.h>

#define DEBUG_PRINTF(...) printf(__VA_ARGS__)

#define DEBUG_INFO(...) \
    printf("[INFO] " __VA_ARGS__)

#define DEBUG_WARN(...) \
    printf("[WARN] " __VA_ARGS__)

#define DEBUG_ERROR(...) \
    printf("[ERROR] " __VA_ARGS__)

#else

#define DEBUG_PRINTF(...) ((void)0)
#define DEBUG_INFO(...) ((void)0)
#define DEBUG_WARN(...) ((void)0)
#define DEBUG_ERROR(...) ((void)0)

#endif

#if defined(DEBUG) && defined(DEBUG_LSM6)
#define LSM6_PRINTF(...) DEBUG_PRINTF("[LSM6] " __VA_ARGS__)

#define LSM6_INFO(...) \
    DEBUG_INFO("[LSM6] " __VA_ARGS__)

#define LSM6_WARN(...) \
    DEBUG_WARN("[LSM6] " __VA_ARGS__)

#define LSM6_ERROR(...) \
    DEBUG_ERROR("[LSM6] " __VA_ARGS__)

#else
#define LSM6_PRINTF(...) DEBUG_PRINTF("[LSM6] " __VA_ARGS__)
#define LSM6_INFO(...) ((void)0)
#define LSM6_WARN(...) ((void)0)
#define LSM6_ERROR(...) ((void)0)
#endif

#endif /* DEBUG_PRINTF_H */