#include "common.h"
#include "utils.h"

#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>

static void sleepMs(int ms) {
    timespec t{ms / 1000, (ms % 1000) * 1000000L};
    while (nanosleep(&t, &t) == -1) {
        if (errno != EINTR) die("nanosleep");
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)) ^ static_cast<unsigned>(getpid()));

    key_t key = ftok(FTOK_PATH, FTOK_ID);
    if (key == -1) die("ftok");
    int shmId = shmget(key, 0, 0);
    if (shmId == -1) die("shmget");
    int semId = semget(key, 0, 0);
    if (semId == -1) die("semget");
    void* addr = shmat(shmId, nullptr, 0);
    if (addr == reinterpret_cast<void*>(-1)) die("shmat");
    SharedState* state = static_cast<SharedState*>(addr);

    sleepMs(rand() % 500);

    semDown(semId, SEM_BUILDING);

    semDown(semId, SEM_MUTEX);
    ++state->inside;
    if (state->inside > state->maxObserved) state->maxObserved = state->inside;
    logMsg("Klient: wchodze (w srodku %d/%d)", state->inside, state->maxInside);
    semUp(semId, SEM_MUTEX);

    sleepMs(100 + rand() % 400);

    semDown(semId, SEM_MUTEX);
    --state->inside;
    ++state->served;
    logMsg("Klient: wychodze (w srodku %d/%d)", state->inside, state->maxInside);
    semUp(semId, SEM_MUTEX);

    semUp(semId, SEM_BUILDING);
    if (shmdt(state) == -1) die("shmdt");
    return EXIT_SUCCESS;
}
