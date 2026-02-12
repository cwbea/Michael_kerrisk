#include <time.h>       
#include "curr_time.h"   


#define BUF_SIZE 1000    

/*
 * Function: currTime
 * ------------------
 *  Returns a string containing the current local time formatted according to
 *  the specification given in 'format' (see strftime(3) for format specifiers).
 *
 *  If 'format' is NULL, we use "%c" as the default format specifier, which 
 *  gives date and time similar to ctime(), but without the trailing newline.
 *
 *  Returns: 
 *    - Pointer to a static buffer containing the formatted time string
 *    - NULL if an error occurs
 */
char *currTime(const char *format)
{
    
    static char buffer[BUF_SIZE];

    
    time_t currentTime;

    
    size_t numChars;

    
    struct tm *timeStruct;

    
    currentTime = time(NULL);

    
    timeStruct = localtime(&currentTime);

    
    if (timeStruct == NULL)
        return NULL;

    
    numChars = strftime(buffer, BUF_SIZE, (format != NULL) ? format : "%c", timeStruct);

  
    return (numChars == 0) ? NULL : buffer;
}


