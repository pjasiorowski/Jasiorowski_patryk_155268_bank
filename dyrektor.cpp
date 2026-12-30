#include "common.h"
#include "utils.h"

#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <sys/ipc.h>
#include <sys/resource.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

union semun {
    int val;
    struct semid_ds* buf;
    unsigned short* array;
};

static int shmId = -1;
static int semId = -1;
static volatile sig_atomic_t stopRequested = 0;

static void onSigint(int) { stopRequested = 1; }

static void cleanup() {
    if (shmId != -1 && shmctl(shmId, IPC_RMID, nullptr) == -1) perror("shmctl(IPC_RMID)");
    if (semId != -1 && semctl(semId, 0, IPC_RMID) == -1) perror("semctl(IPC_RMID)");
}

int main(int argc, char* argv[]) {
    int maxInside = 0, clients = 0;
    int limitDKB = 0, limitDKZ = 0, limitEKH = 0;
    if (argc != 6 || !parseInt(argv[1], 1, 1000, maxInside)
                  || !parseInt(argv[2], 1, 5000, clients)
                  || !parseInt(argv[3], 0, 5000, limitDKB)
                  || !parseInt(argv[4], 0, 5000, limitDKZ)
                  || !parseInt(argv[5], 0, 5000, limitEKH)) {
        fprintf(stderr, "Uzycie: %s N liczba_klientow L1 L2 L3\n"
                        "  N: 1-1000, liczba_klientow: 1-5000\n"
                        "  L1 (DKB), L2 (DKZ), L3 (EKH): 0-5000\n", argv[0]);
        return EXIT_FAILURE;
    }

    rlimit limit{};
    if (getrlimit(RLIMIT_NPROC, &limit) == -1) die("getrlimit");
    if (limit.rlim_cur != RLIM_INFINITY &&
        static_cast<rlim_t>(clients) + 50 > limit.rlim_cur) {
        fprintf(stderr, "Za duzo klientow: limit procesow to %lu\n",
                static_cast<unsigned long>(limit.rlim_cur));
        return EXIT_FAILURE;
    }

    if (atexit(cleanup) != 0) die("atexit");

    struct sigaction sa{};
    sa.sa_handler = onSigint;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, nullptr) == -1) die("sigaction(SIGINT)");
    if (sigaction(SIGTERM, &sa, nullptr) == -1) die("sigaction(SIGTERM)");

    key_t key = ftok(FTOK_PATH, FTOK_ID);
    if (key == -1) die("ftok");

    shmId = shmget(key, sizeof(SharedState), IPC_CREAT | IPC_EXCL | IPC_PERMS);
    if (shmId == -1) die("shmget");
    semId = semget(key, SEM_COUNT, IPC_CREAT | IPC_EXCL | IPC_PERMS);
    if (semId == -1) die("semget");

    void* addr = shmat(shmId, nullptr, 0);
    if (addr == reinterpret_cast<void*>(-1)) die("shmat");
    SharedState* state = static_cast<SharedState*>(addr);
    *state = SharedState{};
    state->maxInside = maxInside;
    state->limitDKB = limitDKB;
    state->limitDKZ = limitDKZ;
    state->limitEKH = limitEKH;

    semun arg{};
    arg.val = maxInside;
    if (semctl(semId, SEM_BUILDING, SETVAL, arg) == -1) die("semctl(SEM_BUILDING)");
    arg.val = 1;
    if (semctl(semId, SEM_MUTEX, SETVAL, arg) == -1) die("semctl(SEM_MUTEX)");

    logMsg("Dyrektor: otwieram bank, N=%d, klientow=%d", maxInside, clients);
    logMsg("Dyrektor: limity przyjec DKB=%d, DKZ=%d, EKH=%d",
           state->limitDKB, state->limitDKZ, state->limitEKH);

    std::vector<pid_t> children;
    for (int i = 0; i < clients && !stopRequested; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            break;
        }
        if (pid == 0) {
            if (signal(SIGINT, SIG_IGN) == SIG_ERR) perror("signal");
            execl("./klient", "klient", static_cast<char*>(nullptr));
            perror("execl(./klient)");
            _exit(EXIT_FAILURE);
        }
        children.push_back(pid);
    }

    bool killed = false;
    size_t finished = 0;
    while (finished < children.size()) {
        if (stopRequested && !killed) {
            logMsg("Dyrektor: przerwanie symulacji");
            semDown(semId, SEM_MUTEX);
            for (pid_t pid : children) {
                if (kill(pid, SIGTERM) == -1 && errno != ESRCH) perror("kill");
            }
            killed = true;
        }
        if (waitpid(-1, nullptr, 0) > 0) ++finished;
        else if (errno != EINTR) die("waitpid");
    }

    logMsg("Dyrektor: zamykam bank. Obsluzonych: %d, maks. w srodku: %d/%d",
           state->served, state->maxObserved, state->maxInside);
    if (shmdt(state) == -1) die("shmdt");
    return EXIT_SUCCESS;
}
