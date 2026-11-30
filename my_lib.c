#include "my_lib.h"
#include <fcntl.h>
void set_nonblock(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL , flags | O_NONBLOCK);
}

void xor_string(char *string, char *mask, int len){
    for(int i = 0; i < len; i++)
        string[i] ^= mask[i];
}