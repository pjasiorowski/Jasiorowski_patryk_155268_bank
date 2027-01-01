#include "common.h"
#include "utils.h"

#include <cstdio>
#include <cstdlib>
#include <sys/ipc.h>
#include <sys/sem.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uzycie: %s stanowisko\n", argv[0]);
        return EXIT_FAILURE;
    }

    key_t key = ftok(FTOK_PATH, FTOK_ID);
    if (key == -1) die("ftok");
    int semId = semget(key, 0, 0);
    if (semId == -1) die("semget");

    logMsg("Pracownik %s: otwieram stanowisko", argv[1]);
    semDown(semId, SEM_CLOSE);
    logMsg("Pracownik %s: koncze prace", argv[1]);
    return EXIT_SUCCESS;
}
