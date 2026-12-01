/*
 * UNITY_OUTPUT_CHAR implementation that turns Unity failure lines into
 * GCC-style diagnostics (see unity_config.h).
 *
 * Unity prints a failed assertion as
 *
 *     <Unity.TestFile>:<line>:<Unity.CurrentTestName>:FAIL<rest of line>
 *
 * This filter streams every character straight to stdout and only holds back
 * the "<test name>:FAIL" part while it is still deciding whether the current
 * line is such a failure line. If it is, "1: error: " is inserted after
 * "<file>:<line>:", giving
 *
 *     <file>:<line>:1: error: <test name>:FAIL<rest of line>
 *
 * Matching uses the exact file and test name Unity is about to print, so
 * Windows drive letters or colons elsewhere in a line cannot confuse it.
 * Nothing is buffered beyond the test name, and no line length limit applies.
 */
#include "unity.h"

#include <stdio.h>

typedef enum
{
    MATCH_FILE,  /* line so far equals a prefix of Unity.TestFile   */
    MATCH_LINE,  /* after "<file>:", reading the line number         */
    MATCH_TAIL,  /* after "<file>:<line>:", holding "<name>:FAIL"   */
    PASS_THROUGH /* not a failure line, or already rewritten         */
} GccOutputState;

static GccOutputState state = MATCH_FILE;
static size_t pos = 0;
static int have_digits = 0;

static void emit(int c)
{
    (void)putchar(c);
}

/* Character i of the virtual string "<test name>:" UnityStrFail, or '\0' at its end. */
static char tail_char(size_t i)
{
    const char* name = Unity.CurrentTestName;
    size_t n = 0;

    while (name[n] != '\0')
    {
        if (n == i)
        {
            return name[n];
        }
        n++;
    }
    if (i == n)
    {
        return ':';
    }
    return UnityStrFail[i - n - 1];
}

static void emit_tail(size_t count)
{
    size_t i;
    for (i = 0; i < count; i++)
    {
        emit(tail_char(i));
    }
}

void UnityGccOutputChar(int c)
{
    if (c == '\n')
    {
        if (state == MATCH_TAIL)
        {
            emit_tail(pos);
        }
        emit(c);
        state = MATCH_FILE;
        pos = 0;
        return;
    }

    switch (state)
    {
    case MATCH_FILE:
        if ((Unity.TestFile != NULL) && (Unity.CurrentTestName != NULL))
        {
            if (Unity.TestFile[pos] != '\0')
            {
                if (c == Unity.TestFile[pos])
                {
                    pos++;
                    emit(c);
                    return;
                }
            }
            else if ((c == ':') && (pos > 0))
            {
                state = MATCH_LINE;
                have_digits = 0;
                emit(c);
                return;
            }
        }
        break;

    case MATCH_LINE:
        if ((c >= '0') && (c <= '9'))
        {
            have_digits = 1;
            emit(c);
            return;
        }
        if ((c == ':') && have_digits)
        {
            state = MATCH_TAIL;
            pos = 0;
            emit(c);
            return;
        }
        break;

    case MATCH_TAIL:
        if (c == tail_char(pos))
        {
            pos++;
            if (tail_char(pos) == '\0')
            {
                const char* severity = "1: error: ";
                while (*severity != '\0')
                {
                    emit(*severity++);
                }
                emit_tail(pos);
                state = PASS_THROUGH;
            }
            return;
        }
        emit_tail(pos);
        break;

    case PASS_THROUGH:
    default:
        break;
    }

    state = PASS_THROUGH;
    emit(c);
}
