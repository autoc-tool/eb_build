/*==================================================================================================
* Sample application entry point for S32K344 (GCC / Ninja build).
==================================================================================================*/

#include <stdint.h>
#include "Mcal.h"

int main(void)
{
    volatile uint32_t loop = 0U;

    for (;;)
    {
        loop++;
    }

    return 0;
}
