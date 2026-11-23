#include "vex.h"
#include "search/calc.h"
#include "search/calc_internal.h"
#include "math/strict_math.h"
#include "re/primitive/char_sequence.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Calc
 * ============================================================================
 * Allocation-free recursive-descent math expression parser: evaluates strings
 * like "sin(rad(90)) * atan(34) * pi" into d64/f32 scalars with full
 * operator precedence (+, -, *, /, %, ^), unary minus, constants (pi, e,
 * tau), and scientific/trigonometric functions. The CalcParser cursor struct
 * lives on the stack, zero heap traffic on the eval path; syntax errors
 * fail closed with false and a fallback value. Lives at R2 as a leaf search
 * behavior.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Calc (search/calc.c, defined in search/calc.h)
 * ============================================================================
 * Fast recursive-descent math parser supporting operator precedence, constants,
 * and scientific / trigonometric functions. Evaluates in-place on the stack.
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   CalcParser {
 *     const utf8 *p;  // current parse cursor into the expression string
 *     bool hasError;  // syntax-error latch, fails the eval closed
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Public Core Functions: (.h)
 *   - Calc_eval(expr, outValue)
 *   - Calc_evalFloat(expr, outValue)
 *   - Calc_evalWithFallback(expr, fallback)
 * Private Core Functions: (.c static)
 *   - skip_whitespace(cp)
 *   - parse_primary(cp)
 *   - parse_factor(cp)
 *   - parse_term(cp)
 *   - parse_expression(cp)
 * ============================================================================
 */



;;SETTER
static inline fn CalcParser_setHasError(CalcParser *s, bool v)
{
    (*s).hasError = v;
}
;;GETTER
static inline const utf8 * CalcParser_p(const CalcParser *s)
{
    return (*s).p;
}
;;SETTER
static inline fn CalcParser_setP(CalcParser *s, const utf8 * v)
{
    (*s).p = v;
}


/** Advances the parser cursor past ASCII whitespace. */
static fn skip_whitespace(CalcParser *cp) {
    while (*CalcParser_p(cp) != '\0' && isspace((u8)*CalcParser_p(cp))) {
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);
    }
}

static d64 parse_expression(CalcParser *cp);

/** Parses a number, parenthesized expression, constant, or supported function call. */
static d64 parse_primary(CalcParser *cp) {
    skip_whitespace(cp);
    if (*CalcParser_p(cp) == '\0') {
        CalcParser_setHasError(cp, true);
        return 0.0;
    }

    if (*CalcParser_p(cp) == '+') {
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        return parse_primary(cp);
    }
    if (*CalcParser_p(cp) == '-') {
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        return -parse_primary(cp);
    }

    if (*CalcParser_p(cp) == '(') {
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        d64 val = parse_expression(cp);
        skip_whitespace(cp);
        if (*CalcParser_p(cp) == ')') {
            CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        } else {
            CalcParser_setHasError(cp, true);
        }
        return val;
    }

    if (isdigit((u8)*CalcParser_p(cp)) || *CalcParser_p(cp) == '.') {
        utf8 *endptr = nullptr;
        d64 val = strtod(CalcParser_p(cp), &endptr);
        if (endptr == CalcParser_p(cp)) {
            CalcParser_setHasError(cp, true);
            return 0.0;
        }
        CalcParser_setP(cp, endptr);
        return val;
    }

    if (isalpha((u8)*CalcParser_p(cp)) || *CalcParser_p(cp) == '_') {
        utf8 name[32];
        bytes n = 0;
        while ((isalnum((u8)*CalcParser_p(cp)) || *CalcParser_p(cp) == '_') && n < sizeof(name) - 1) {
            name[n++] = (utf8) tolower((u8)*CalcParser_p(cp));
            CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        }
        name[n] = '\0';
        skip_whitespace(cp);

        CharSequence nameSeq = CharSequence_cstr(name);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("pi")))
            return STRICT_MATH_PI;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("e")))
            return STRICT_MATH_E;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("tau")))
            return STRICT_MATH_TAU;

        if (*CalcParser_p(cp) != '(') {
            CalcParser_setHasError(cp, true);
            return 0.0;
        }
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);

        d64 arg1 = parse_expression(cp);
        d64 arg2 = 0.0;
        d64 arg3 = 0.0;
        skip_whitespace(cp);
        if (*CalcParser_p(cp) == ',') {
            CalcParser_setP(cp, CalcParser_p(cp) + 1u);
            arg2 = parse_expression(cp);
            skip_whitespace(cp);
            if (*CalcParser_p(cp) == ',') {
                CalcParser_setP(cp, CalcParser_p(cp) + 1u);
                arg3 = parse_expression(cp);
                skip_whitespace(cp);
            }
        }
        if (*CalcParser_p(cp) == ')') {
            CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        } else {
            CalcParser_setHasError(cp, true);
            return 0.0;
        }

        if (CharSequence_equals(nameSeq, CharSequence_cstr("sin")))
            return sin(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("cos")))
            return cos(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("tan")))
            return tan(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("asin")))
            return asin(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("acos")))
            return acos(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("atan")))
            return atan(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("atan2")))
            return atan2(arg1, arg2);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("rad")))
            return arg1 * STRICT_MATH_DEG_TO_RAD;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("deg")))
            return arg1 * STRICT_MATH_RAD_TO_DEG;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("sqrt")))
            return arg1 >= 0.0 ? sqrt(arg1) : 0.0;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("invsqrt")))
            return arg1 > 0.0 ? 1.0 / sqrt(arg1) : 0.0;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("abs")))
            return fabs(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("round")))
            return round(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("floor")))
            return floor(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("ceil")))
            return ceil(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("min")))
            return arg1 < arg2 ? arg1 : arg2;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("max")))
            return arg1 > arg2 ? arg1 : arg2;
        if (CharSequence_equals(nameSeq, CharSequence_cstr("clamp")))
            return StrictMath_clampD(arg1, arg2, arg3);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("pow")))
            return pow(arg1, arg2);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("exp")))
            return exp(arg1);
        if (CharSequence_equals(nameSeq, CharSequence_cstr("log")))
            return arg1 > 0.0 ? log(arg1) : 0.0;

        CalcParser_setHasError(cp, true);
        return 0.0;
    }

    CalcParser_setHasError(cp, true);
    return 0.0;
}

/** Parses exponentiation with right-associative precedence. */
static d64 parse_factor(CalcParser *cp) {
    d64 base = parse_primary(cp);
    skip_whitespace(cp);
    while (*CalcParser_p(cp) == '^') {
        CalcParser_setP(cp, CalcParser_p(cp) + 1u);
        d64 expVal = parse_factor(cp);
        base = pow(base, expVal);
        skip_whitespace(cp);
    }
    return base;
}

/** Parses multiplication, division, and remainder above additive precedence. */
static d64 parse_term(CalcParser *cp) {
    d64 left = parse_factor(cp);
    skip_whitespace(cp);
    while (*CalcParser_p(cp) == '*' || *CalcParser_p(cp) == '/' || *CalcParser_p(cp) == '%') {
        utf8 op = *CalcParser_p(cp); CalcParser_setP(cp, CalcParser_p(cp) + 1);
        d64 right = parse_factor(cp);
        if (op == '*') {
            left *= right;
        } else if (op == '/') {
            if (right == 0.0) {
                CalcParser_setHasError(cp, true);
                return 0.0;
            }
            left /= right;
        } else if (op == '%') {
            if (right == 0.0) {
                CalcParser_setHasError(cp, true);
                return 0.0;
            }
            left = fmod(left, right);
        }
        skip_whitespace(cp);
    }
    return left;
}

/** Parses left-associative addition and subtraction expressions. */
static d64 parse_expression(CalcParser *cp) {
    d64 left = parse_term(cp);
    skip_whitespace(cp);
    while (*CalcParser_p(cp) == '+' || *CalcParser_p(cp) == '-') {
        utf8 op = *CalcParser_p(cp); CalcParser_setP(cp, CalcParser_p(cp) + 1);
        d64 right = parse_term(cp);
        if (op == '+') {
            left += right;
        } else {
            left -= right;
        }
        skip_whitespace(cp);
    }
    return left;
}

/** Evaluates a complete expression into outValue; leaves output unchanged on failure. */
bool Calc_eval(const utf8 *expr, d64 *outValue) {
    if (!expr || !outValue)
        return false;
    CalcParser cp;
    cp.p = expr;
    cp.hasError = false;
    skip_whitespace(&cp);
    if (*cp.p == '\0')
        return false;

    d64 res = parse_expression(&cp);
    skip_whitespace(&cp);
    if (cp.hasError || *cp.p != '\0') {
        return false;
    }
    *outValue = res;
    return true;
}

/** Evaluates an expression and converts its result to f32 on success. */
bool Calc_evalFloat(const utf8 *expr, f32 *outValue) {
    if (!outValue)
        return false;
    d64 d = 0.0;
    if (!Calc_eval(expr, &d))
        return false;
    *outValue = (f32) d;
    return true;
}

/** Evaluates an expression, returning fallback when parsing or evaluation fails. */
d64 Calc_evalWithFallback(const utf8 *expr, d64 fallback) {
    d64 d = 0.0;
    if (Calc_eval(expr, &d))
        return d;
    return fallback;
}
