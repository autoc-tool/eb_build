/*==================================================================================================
* Sample application entry point for S32K344 (GCC / Ninja build).
==================================================================================================*/

#include <stdint.h>
#include "Mcal.h"
volatile uint32_t loop = 0U;
volatile uint32_t counter = 100U;
int main(void)
{

    volatile uint32_t i;

    for (i = 0U; i < 10U; i++)
    {
        loop++;
        counter += 5U;
    }

    while(1);
    return 0;
}
