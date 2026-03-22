/**
* @file clog.h
* @brief This file includes macros and functions for colored logging.
*
* @arg [#] DBG - GRAY: Used for printing debugging information
* @arg [*] TRACE - GRAY: Used for tracing information
* @arg [+] INFO - GREEN: Used form informational messages
* @arg [-] WARN - YELLOW: Used for warning messages that might not be errors
* @arg [!] EMERG - RED: Used for error messages that are errors.
*
* @example clog(INFO, "This is an informational message");
* @note clog messages will only be displayed when debugging is enabled. If NDEBUG is defined then no messages will be displayed.
* @note Each message will include additional information (PREFIX FILENAME LINE NUMBER MESSAGE) This information will be the color assigned
* above.
*/

#ifndef CLOG_CLOG_H
#define CLOG_CLOG_H

#include <stdio.h>
#include <string.h>
#include <fcntl.h>


#ifndef NDEBUG

#define LOG_LEVEL DBG /* Raise as desired */

typedef enum {
    DBG,
    TRACE,
    INFO,
    WARN,
    EMERG
} log_level_t;

#define COLOR_NONE "\033[0m"
#define COLOR_GRAY "\033[37m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_RED "\033[31m"
#define COLOR_BOLD "\033[1m"

#define PREFIX_GRAY "[#] DEBUG: "
#define PREFIX_ASTER "[*] TRACE: "
#define PREFIX_PLUS "[+] INFO: "
#define PREFIX_MINUS "[-] WARN: "
#define PREFIX_EXCLAM "[!] EMERG: "

#define PREFIX(level)                \
    (level == DBG     ? PREFIX_GRAY  \
     : level == TRACE ? PREFIX_ASTER \
     : level == INFO  ? PREFIX_PLUS  \
     : level == WARN  ? PREFIX_MINUS \
                      : PREFIX_EXCLAM)

#define COLOR(level)                               \
    (level == DBG || level == TRACE ? COLOR_GRAY   \
     : level == INFO                ? COLOR_GREEN  \
     : level == WARN                ? COLOR_YELLOW \
                                    : COLOR_RED)

#define __FILENAME__ \
    (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

#define clog(level, ...)                                                        \
    do {                                                                        \
        if (level >= LOG_LEVEL) {                                               \
            (void) fprintf(stderr, "%s%s%s%s%s:%d%s ", COLOR(level),            \
                           PREFIX(level), COLOR_NONE, COLOR_BOLD, __FILENAME__, \
                           __LINE__, COLOR_NONE);                               \
            (void) fprintf(stderr, __VA_ARGS__);                                \
            (void) fprintf(stderr, "\n");                                       \
        }                                                                       \
    } while (0)

#else

#define clog(level, ...) ((void) 0)

#endif

#endif//CLOG_CLOG_H
