#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

#include "../../src/ipc/includes/ipc_pipe.hpp"

int
main()
{
    IPC_pipe pipe;

    assert(pipe.create_pipe());

    pid_t pid = fork();

    assert(pid != -1);

    if (pid == 0)
    {
        pipe.close_read_end();

        int ret = pipe.write_to_pipe("hello");

        assert(ret == 0);

        exit(0);
    }

    pipe.close_write_end();

    std::string msg = pipe.read_pipe();

    waitpid(pid, NULL, 0);

    assert(msg == "hello");

    std::cout << "test_ipc_pipe passed\n";

    return 0;
}
