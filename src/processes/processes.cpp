#include "processes.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cerrno>
#include <string>

int runSuppliers(int shmId, int semId)
{
    int started = 0;
    int result = 0;

    for (int i = 1; i <= 4; i++)
    {
        pid_t childPid = fork();

        if (childPid == -1)
        {
            perror("fork");
            result = 1;
            break;
        }

        // Proces dostawcy
        if (childPid == 0)
        {
            // Konwersja argumentow na tekst
            std::string componentType = std::to_string(i);
            std::string sharedMemoryId = std::to_string(shmId);
            std::string semaphoreId = std::to_string(semId);

            // Uruchomienie dostawcy z identyfikatorami IPC
            execl("./build/supplier", "supplier",
                componentType.c_str(),
                sharedMemoryId.c_str(),
                semaphoreId.c_str(),
                nullptr);

            perror("execl");
            _exit(1);
        }

        started++;
    }

    // Oczekiwanie na zakonczenie wszystkich dostawcow
    while (started > 0)
    {
        int status;

        pid_t finishedPid = waitpid(-1, &status, 0);

        // Obsluga bledu oczekiwania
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