#include "http.h"
#include "upload_core.h"
void handle_client(int fd){pkg_handle(fd);}
void *client_thread_entry(void *arg){int fd=(int)(intptr_t)arg;handle_client(fd);sceNetSocketClose(fd);__sync_fetch_and_sub(&g_client_count,1);return NULL;}
