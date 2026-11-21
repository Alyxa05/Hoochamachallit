#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include "../../Common/inc/hooch.h"
#include "../inc/DC.h"
#include "rand.c"

/*
 * File         :
 *   dataCreator.c
 * Project      :
 *   Hoochamacallit
 * Programmers  :
 *   Alyx Deland, Josh Ducharme-Baribeau, Erik Vankooy
 * First Version:
 *   11/11/2026
 * Description  :
 *
 */

static volatile sig_atomic_t stopRequested = 0;



int main() {

    if (!msgID) {
        loop();
    }
    else
    {
        
    }
    // Call msgTime(), int returned is num seconds to sleep.
    // Call msgActual(), int returned is status to communicate to DR.
    // If msgActual() returns 0, send message, then exit.
    msgsnd(mid, &(MachineMsg){0}, sizeof(aMessage), 0);
}