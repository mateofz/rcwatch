#pragma once

#include <string>
#include <unistd.h>


#define READ_FD 0
#define WRITE_FD 1


class IPC_pipe
{
private:
    int fd[2];

    static constexpr int buffer_size = 512;


public:

    IPC_pipe();

    bool create_pipe();


    std::string read_pipe();


    int write_to_pipe(const std::string& text);


    void close_read_end();

    void close_write_end();

    void close_pipe();


    ~IPC_pipe();
};
