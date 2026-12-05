/* Named record table add (0x00053E20). Reference build
 * OOGIE-XBOX-US-RETAIL. Names inferred. */
#include <string.h>
#include "a50.h"

/* 0x00053E20: add (name, value) to the record table unless that exact pair
 * is already there; clears the dirty flag after adding. */
void a50_RecAdd(const char *name, int value)
{
    volatile int32_t *count = &a50_recCount;   /* re-read every pass */
    int i;
    for (i = 0; i < *count; i++) {
        if (strcmp(a50_recs[i].name, name) == 0 && a50_recs[i].value == value)
            return;
    }
    strcpy(a50_recs[i].name, name);
    a50_recs[*count].value = value;
    (*count)++;
    a50_recDirty = 0;
}
