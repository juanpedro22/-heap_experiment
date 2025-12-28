#include <stdlib.h>
#include <kernel/dpl/DebugP.h>

#include "ti_drivers_config.h"
#include "ti_board_config.h"

#include "FreeRTOS.h"
#include "task.h"

/* =========================================================
 *  HEAP DO FREERTOS (APPLICATION OWNED)
 * ========================================================= */

__attribute__((aligned(portBYTE_ALIGNMENT)))
uint8_t ucHeap[ configTOTAL_HEAP_SIZE ];


int main(void)
{
    System_init();
    Board_init();

    void *p1;
    void *p2;
    void *p3;
    void *p4;

    /* 🔴 EXPERIMENTO 1 — primeira alocação */
    p1 = pvPortMalloc(32);
    configASSERT(p1 != NULL);
    busy_delay();   /* breakpoint aqui */

    /* 🔴 EXPERIMENTO 1 — segunda alocação */
    p2 = pvPortMalloc(64);
    configASSERT(p2 != NULL);
    busy_delay();   /* breakpoint aqui */

    /* 🔴 EXPERIMENTO 1 — terceira alocação*/
    p3 = pvPortMalloc(48);
    configASSERT(p3 != NULL);
    busy_delay();   /* breakpoint aqui */

    /* 🔴 EXPERIMENTO 2 — fragmentação interna */
    p3 = pvPortMalloc(3);
    configASSERT(p3 != NULL);
    busy_delay();   /* breakpoint aqui */

    /* 🔴 EXPERIMENTO 4 — liberação intermediária */
    vPortFree(p2);
    busy_delay();   /* breakpoint aqui */

    /* 🔴 EXPERIMENTO 5 — nova alocação maior */
    p4 = pvPortMalloc(48);
    configASSERT(p4 != NULL);
    busy_delay();   /* breakpoint aqui */

    /* Mantém o sistema parado para inspeção */
    while (1)
    {
        __asm volatile ("nop");
    }
}