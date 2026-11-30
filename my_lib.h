#pragma once



#ifdef __SERVER__

void set_nonblock(int fd);
void handle_connection(int server_fd);


#endif

void xor_string(char *string, char *mask, int len);
void new_key(char *old_key, int seed);