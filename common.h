#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>

constexpr const char* FTOK_PATH = ".";
constexpr int FTOK_ID = 'B';

constexpr int IPC_PERMS = 0600;

constexpr const char* LOG_FILE = "raport.txt";

enum SemIndex {
    SEM_BUILDING = 0,
    SEM_MUTEX,
    SEM_CLOSE,
    SEM_COUNT
};

struct SharedState {
    int maxInside;
    int inside;
    int maxObserved;
    int served;
    int limitDKB;
    int limitDKZ;
    int limitEKH;
};

#endif
