#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <signal.h>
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
/*
* Function   : handleSignal
* Desctiption:
*   Signal handler for graceful termination.
* Parameters :
*   int sigNum - Recieved signal
* Returns    : None
*/
static void handleSignal(int sigNum) {
    (void)sigNum;
    stopRequested = 1;
}

/*
* Function   : getStatusDescripton
* Desctiption:
*   Maps Status codes to human readable string
* Parameters :
*   int state - Status code
* Returns    :
*   const char* - Status descrtiption
*/
static const char* getStatusDescription(int state) {
    switch (state)
    {
        case STATE_GOOD: return "Clear Skies";
        case STATE_HYDRAULIC_BAD: return "Hydraulic Pressure Fault";
        case STATE_SAFETY_BAD: return "Safety Button Fault";
        case STATE_NO_STUFF: return "No Raw Materials";
        case STATE_TOO_HOT: return "Temperature Out Of Range";
        case STATE_HUMAN_OOPS: return "Operator Error";
        case STATE_DEAD_OFFLINE: return "Machine Off-line";
        default: return "Unknown Status";
    }
}

/*
* Function   : handleSignal
* Desctiption:
*   Signal handler for graceful termination.
* Parameters :
*   int sigNum - Recieved signal
* Returns    : None
*/
static int waitForMessageQueue(key_t msgKey) {
    int queueID = -1;

    while (!stopRequested) {
        queueID = msgget(msgKey, 0);
        if (queueID != -1) return queueID;
        sleep(QUEUE_WAIT_SEC);
    }
    return -1;
}

/*
* Function   : handleSignal
* Desctiption:
*   Signal handler for graceful termination.
* Parameters :
*   int sigNum - Recieved signal
* Returns    : None
*/
static int sendStatus(int queueID, pid_t pid, int state) {
    MachineMsg msg;
    msg.mtype = 1;
    msg.machinePid = pid;
    msg.state = state;

    size_t payloadSize = sizeof(MachineMsg) - sizeof(long);

    if (msgsnd(queueID, &msg, payloadSize,0) == -1) return -1;
    else return 0;
}

/*
* Function   : handleSignal
* Desctiption:
*   Signal handler for graceful termination.
* Parameters :
*   
* Returns    :
*   Null - Die if no logFile.
*/
static void logStatus(pid_t pid, int state) {
    FILE* logFile = fopen(LOG_FILE_PATH, "a");
    if (logFile == NULL) return;
    
    time_t now = time(NULL);
    struct tm* localTime = localtime(&now);
    char timeBuff[32] = {0};

    if (localTime != NULL) {
        strftime(timeBuff, sizeof(timeBuff), "%Y-%m-%d %H:%M:%S", localTime);
    }
    fprintf(logFile, "[%s]: DC [%d] MSG SENT; Status %d (%s)\n",
            timeBuff, (int)pid, state, getStatusDescription(state));
    fclose(logFile);
}

int main() {
    struct sigaction sa = {0};
    sa.sa_handler = handleSignal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    initRandom();
    pid_t myPid = getpid();
    key_t msgKey = ftok(FTOK_PATH, HOOCH_KEY_ID);

    // Die if no key, wait for queue, then die if no
    // queue after waiting
    if (msgKey == -1) return EXIT_FAILURE;
    int queueID = waitForMessageQueue(msgKey);
    if (queueID == -1) return EXIT_SUCCESS;

    int currentState = STATE_GOOD;
    if (sendStatus(queueID, myPid, currentState) == -1) return EXIT_FAILURE;
    logStatus(myPid, currentState);

    // If not stop rq'd, sleep for rand time, break if rq'd
    // set rand state, log then break if fail, same if state 6
    while (!stopRequested) {
        int sleepDuration = msgTime();
        sleep ((unsigned int)sleepDuration);
        
        if (stopRequested) break;

        currentState = msgActual();

        if (sendStatus(queueID, myPid, currentState) == -1) {            
            logStatus(myPid, currentState);
            break;
        }

        if (currentState == STATE_DEAD_OFFLINE) {
            logStatus(myPid, currentState);
            break;
        }
    }
    return EXIT_SUCCESS;
}