#include <cassert>
#include <cstdlib>
#include <iostream>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../src/includes/process.hpp"

int
main()
{
    pid_t pid = fork();

    assert(pid != -1);

    if (pid == 0)
    {
        sleep(30);
        exit(0);
    }

    Process_checker pc(pid);

    assert(pc.process_alive());

    kill(pid, SIGKILL);

    waitpid(pid, NULL, 0);

    assert(!pc.process_alive());

    std::cout << "test_process passed\n";

    return 0;
}
