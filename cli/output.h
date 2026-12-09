#ifndef OUTPUT_H
#define OUTPUT_H

void emit_info(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_success(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_error(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_warning(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_install(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_remove(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
void emit_upgrade(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));

#endif
