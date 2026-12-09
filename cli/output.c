#include <stdio.h>
#include <stdarg.h>

#include "output.h"

#define INFO "\033[34m>\033[0m "    // Blue
#define SUCCESS "\033[32m=\033[0m " // Green
#define ERROR "\033[31m!\033[0m "   // Red
#define WARNING "\033[33m~\033[0m " // Yellow
#define INSTALL "\033[32m+\033[0m " // Green
#define REMOVE "\033[31m-\033[0m "  // Red
#define UPGRADE "\033[36mU\033[0m " // Cyan

__attribute__((format(printf, 3, 0)))
static void emit(FILE *stream, const char *prefix, const char *fmt, va_list args)
{
    fputs(prefix, stream);

    vfprintf(stream, fmt, args);

    fputc('\n', stream);
}

void emit_info(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stdout, INFO, fmt, args);

    va_end(args);
}

void emit_success(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stdout, SUCCESS, fmt, args);

    va_end(args);
}

void emit_error(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stderr, ERROR, fmt, args);

    va_end(args);
}

void emit_warning(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stderr, WARNING, fmt, args);

    va_end(args);
}

void emit_install(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stdout, INSTALL, fmt, args);

    va_end(args);
}

void emit_remove(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stdout, REMOVE, fmt, args);

    va_end(args);
}

void emit_upgrade(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);

    emit(stdout, UPGRADE, fmt, args);

    va_end(args);
}
