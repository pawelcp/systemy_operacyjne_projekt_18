#include "processes.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cerrno>

int runSuppliers()
{
    int started = 0;
    int result = 0;

    // Tworzenie czterech niezaleznych dostawcow
    for (int i = 1; i <= 4; i++)
    {
        pid_t childPid = fork();

        // Blad tworzenia procesu
        if (childPid == -1)
        {
            perror("fork");
            result = 1;
            break;
        }

        // Proces dostawcy
        if (childPid == 0)
        {
            std::cout << "Dostawca P" << i
                      << " | PID: " << getpid()
                      << " | PPID: " << getppid()
                      << std::endl;

            // Symulacja pracy dostawcy
            sleep(3);

            return 0;
        }

        // Tylko rodzic zwieksza licznik procesow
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