#include "includes/ipc_pipe.hpp"


IPC_pipe::IPC_pipe()
{
    fd[READ_FD] = -1;
    fd[WRITE_FD] = -1;
}



bool IPC_pipe::create_pipe()
{
    return pipe(fd) == 0;
}



std::string IPC_pipe::read_pipe()
{
    char buffer[buffer_size];

    int n = read(
        fd[READ_FD],
        buffer,
        buffer_size - 1
    );


    if (n <= 0)
        return "";


    buffer[n] = '\0';

    return std::string(buffer);
}




int IPC_pipe::write_to_pipe(const std::string& text)
{
    int n = write(
        fd[WRITE_FD],
        text.c_str(),
        text.size()
    );


    if (n == -1)
        return 1;


    return 0;
}





void IPC_pipe::close_read_end()
{
    if (fd[READ_FD] != -1)
    {
        close(fd[READ_FD]);
        fd[READ_FD] = -1;
    }
}





void IPC_pipe::close_write_end()
{
    if (fd[WRITE_FD] != -1)
    {
        close(fd[WRITE_FD]);
        fd[WRITE_FD] = -1;
    }
}





void IPC_pipe::close_pipe()
{
    close_read_end();
    close_write_end();
}





IPC_pipe::~IPC_pipe()
{
    close_pipe();
}
