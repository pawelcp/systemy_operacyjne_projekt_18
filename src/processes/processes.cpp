#include "processes.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cerrno>
#include <string>

static bool startProcess(const char* path, const char* name,
                         int type, int shmId, int semId)
{
    pid_t childPid = fork();

    if (childPid == -1)
    {
        perror("fork");
        return false;
    }

    // Proces potomny
    if (childPid == 0)
    {
        // Konwersja argumentow na tekst
        std::string processType = std::to_string(type);
        std::string sharedMemoryId = std::to_string(shmId);
        std::string semaphoreId = std::to_string(semId);

        // Uruchomienie odpowiedniego programu
        execl(path, name,
              processType.c_str(),
              sharedMemoryId.c_str(),
              semaphoreId.c_str(),
              nullptr);

        perror("execl");
        _exit(1);
    }

    return true;
}

int runProcesses(int shmId, int semId)
{
    int started = 0;
    int result = 0;

    // Uruchomienie czterech dostawcow
    for (int i = 1; i <= 4; i++)
    {
        if (!startProcess("./build/supplier", "supplier",
                          i, shmId, semId))
        {
            result = 1;
            break;
        }

        started++;
    }

    // Uruchomienie dwoch stanowisk produkcyjnych
    if (result == 0)
    {
        for (int i = 1; i <= 2; i++)
        {
            if (!startProcess("./build/station", "station",
                              i, shmId, semId))
            {
                result = 1;
                break;
            }

            started++;
        }
    }

    // Oczekiwanie na zakonczenie wszystkich procesow
    while (started > 0)
    {
        int status;

        pid_t finishedPid = waitpid(-1, &status, 0);

        if (finishedPid == -1)
        {
            // Ponowienie oczekiwania po przerwaniu przez sygnal
            if (errno == EINTR)
            {
                continue;
            }

            perror("waitpid");
            return 1;
        }

        started--;

        // Sprawdzenie poprawnosci zakonczenia procesu
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        {
            result = 1;
        }

        std::cout << "Rodzic odebral status procesu PID: "
                  << finishedPid << std::endl;
    }

    return result;
}