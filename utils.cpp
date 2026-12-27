#include "utils.h"
#include "common.h"

#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

void die(const char* what) {
    perror(what);
    exit(EXIT_FAILURE);
}

bool parseInt(const char* text, int min, int max, int& out) {
    char* end = nullptr;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') return false;
    if (value < min || value > max) return false;
    out = static_cast<int>(value);
    return true;
}

void logMsg(const char* fmt, ...) {
    char text[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);

    time_t now = time(nullptr);
    char stamp[16];
    strftime(stamp, sizeof(stamp), "%H:%M:%S", localtime(&now));

    char line[320];
    int len = snprintf(line, sizeof(line), "[%s][%d] %s\n",
                       stamp, static_cast<int>(getpid()), text);
    if (len >= static_cast<int>(sizeof(line))) len = sizeof(line) - 1;

    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd == -1) die("open(raport)");
    if (write(fd, line, len) == -1) die("write(raport)");
    if (close(fd) == -1) die("close(raport)");
    if (write(STDOUT_FILENO, line, len) == -1) die("write(stdout)");
}

static void semChange(int semId, int index, int delta) {
    sembuf op{};
    op.sem_num = static_cast<unsigned short>(index);
    op.sem_op = static_cast<short>(delta);
    op.sem_flg = SEM_UNDO;
    while (semop(semId, &op, 1) == -1) {
        if (errno != EINTR) die("semop");
    }
}

void semDown(int semId, int index) { semChange(semId, index, -1); }
void semUp(int semId, int index) { semChange(semId, index, 1); }
