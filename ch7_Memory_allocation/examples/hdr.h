#ifndef HDR_H
#define HDR_H

/* Standard headers */
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

/* Custom headers */
#include "get_num.h"         /* Functions for numeric arguments (getInt(), getLong()) */
#include "error_functions.h" /* Error-handling functions */

/* Type definitions used by many programs */
typedef enum { FALSE, TRUE } Boolean;

/* Common macros */
#define min(m, n) ((m) < (n) ? (m) : (n))
#define max(m, n) ((m) > (n) ? (m) : (n))

/* Notes:
   - Prevents accidental double inclusion
   - Prototypes for many system calls and standard I/O functions
   - EXIT_SUCCESS and EXIT_FAILURE constants
   - Declares errno and defines error constants
   - Commonly used string-handling functions
*/

#endif /* HDR_H */


