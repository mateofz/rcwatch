#pragma once

#include <sys/types.h>




enum liveness_status
{
    ALIVE = 1,
    NOT_ALIVE = 0,
    UNKNOWN = -1
};


enum zombie_status
{
    ZOMBIE = 1,
    NOT_ZOMBIE = 0,
    ZOMBIE_UNKNOWN = -1
};




int is_alive (pid_t pid);
int is_zombie (pid_t pid);
int check_liveness (pid_t pid);