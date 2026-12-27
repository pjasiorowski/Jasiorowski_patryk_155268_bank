#ifndef UTILS_H
#define UTILS_H

[[noreturn]] void die(const char* what);

bool parseInt(const char* text, int min, int max, int& out);

void logMsg(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

void semDown(int semId, int index);
void semUp(int semId, int index);

#endif
