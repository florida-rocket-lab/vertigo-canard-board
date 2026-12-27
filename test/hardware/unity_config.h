#ifndef UNITY_CONFIG_H
#define UNITY_CONFIG_H

#include <stdio.h>

#define UNITY_OUTPUT_START() ((void)0)
#define UNITY_OUTPUT_CHAR(c) ((void)putchar(c))
#define UNITY_OUTPUT_FLUSH() ((void)fflush(stdout))
#define UNITY_OUTPUT_COMPLETE() ((void)fflush(stdout))

#endif /* UNITY_CONFIG_H */
