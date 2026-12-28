// Producer-Consumer synchronization problem

#include <errno.h>

#define PLAIN 0
#define CHOC 1
#define SHUG 2

#define SEMKEY 456
union semun {
    int              val;    /* Value for SETVAL */
    struct semid_ds *buf;    /* Buffer for IPC_STAT, IPC_SET */
    unsigned short  *array;  /* Array for GETALL, SETALL */
    struct seminfo  *__buf;  /* Buffer for IPC_INFO (Linux-specific) */
};