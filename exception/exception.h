#ifndef EXCEPTION_EXCEPTION_H
#define EXCEPTION_EXCEPTION_H

/**
 * exception/exception.h, THE exception directory header.
 * One include for the whole exception surface: the Exception record plus the
 * Try family (try_code, try_value, try_ptr). Sub-headers stay includable
 * individually; this header is the door engine code uses.
 */

#include "vex.h"
#include <stdarg.h>

#include "exception/try_code.h"
#include "exception/try_value.h"
#include "exception/try_ptr.h"
#include "oop/vexspoke_type.h"

/** Categories of runtime exceptions */
typedef enum ExceptionCategory {
    EXCEPTION_RUNTIME = 0,
    EXCEPTION_WINDOW,
    EXCEPTION_GRAPHICS,
    EXCEPTION_NULL_POINTER,
    EXCEPTION_ILLEGAL_STATE,
    EXCEPTION_IO,
    EXCEPTION_OUT_OF_MEMORY
} ExceptionCategory;

/**
 * u64 type         - TYPE_EXCEPTION_SINGLETON
 * string site - e.g. "GraphicsLoop::setGraphicsLoop"
 * string file - __FILE__
 * i32 line         - __LINE__
 * utf8 *message    - Dynamically allocated diagnostic message (0..N, no hardcoded capacity)
 * utf8 *details    - Dynamically allocated variable / context dump (0..N, no hardcoded capacity)
 */
typedef struct Exception {
    u64 type;
    ExceptionCategory category;
    string site;
    string file;
    i32 line;
    utf8 *message;
    utf8 *details;
} Exception;

/**
 * Construct a diagnostic record. The empty form has no allocated strings;
 * formatted forms own their message until Exception_free.
 */
Exception Exception_0();
Exception Exception_5(ExceptionCategory category, string site,
                      string file, i32 line, string fmt, ...);
Exception Exception_6(ExceptionCategory category, string site,
                      string file, i32 line, string fmt, ...);
Exception Exception_7(ExceptionCategory category, string site,
                      string file, i32 line, string fmt, ...);
Exception Exception_8(ExceptionCategory category, string site,
                      string file, i32 line, string fmt, ...);
#define Exception(...) CONSTRUCTOR_DISPATCH(Exception, __VA_ARGS__)

/** Append or set context/variable details */
fn Exception_setDetails(Exception *self, string fmt, ...);
fn Exception_setDetailsV(Exception *self, string fmt, va_list args);

/** Free dynamically allocated diagnostic strings */
fn Exception_free(Exception *self);

/** Human-readable category string */
string Exception_categoryName(ExceptionCategory category);

/** Print Java-style runtime exception diagnostic banner to stderr */
fn Exception_print(readonly Exception *self);

#endif /** EXCEPTION_EXCEPTION_H */
