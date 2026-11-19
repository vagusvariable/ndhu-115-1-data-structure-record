// p2.c

#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>       /* For O_* constants */
#include <string.h>

#include <stdio.h>
#include <stdlib.h> // exit

#include <sched.h>  // sched_yield

// Layout must be identical in p1.c and p2.c (each defines its own copy).
struct message {
    int lock;           // spinlock: 0 = free, 1 = held. Protects commit only.
    char message[100];  // handel by commit
                        // NOT protected by lock. Ownership is handed over via commit:
                        //   commit == 0: p1 may write, p2 must not touch
                        //   commit == 1: p2 may read,  p1 must not touch
                        // Null-terminated; "exit\n" tells p2 to terminate.

    // lock must be held when using these:
    int commit;         // handshake flag: 0 = p1 owns message, 1 = p2 owns message
};

static inline void
acquire(volatile int *lock)
{
    // ref: https://gcc.gnu.org/onlinedocs/gcc-16.2.0/gcc/_005f_005fatomic-Builtins.html#index-_005f_005fatomic_005fexchange_005fn
    // On RISC-V:
    //  ld      a5,-24(s0)   # a5 = a0
    //  li      a4,1
    //  amoswap.w.aq    a4,a4,(a5)
    while (__atomic_exchange_n(lock, 1, __ATOMIC_ACQUIRE) == 1)
        sched_yield(); // give up cpu
}

static inline void
release(volatile int *lock)
{
    if (__atomic_load_n(lock, __ATOMIC_RELAXED) != 1) {
        printf("error: not holding lock\n");
        exit(1);
    }

    // ref: https://gcc.gnu.org/onlinedocs/gcc-16.2.0/gcc/_005f_005fatomic-Builtins.html#index-_005f_005fatomic_005fstore_005fn
    // On RISC-V:
    //  ld      a5,-24(s0)  # a5 = a0
    //  fence   rw,w
    //  sw      zero,0(a5)
    __atomic_store_n(lock, 0, __ATOMIC_RELEASE);
}

int main(int argc, char **argv)
{
    // Attach to the existing shm object (no O_CREAT). Needs O_RDWR: we write commit and the lock.
    // Name should be "/message" per POSIX; Linux tolerates the missing slash.
    int fd = shm_open("message", O_RDWR, 0);
    // MAP_SHARED: same physical pages as p1's mapping. volatile: no register caching.
    volatile struct message *p = mmap(NULL, sizeof(struct message),
                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    /* read loop */
    int do_exit = 0;
    while(1) {
        // wait for p1
        while(1) {
            acquire(&p->lock);
            int done = (p->commit == 1);  // 1 = p1 has handed a message over
            release(&p->lock);
            if(done) break;
            sched_yield();  // don't burn CPU while waiting
        }

        // do print
        // Read outside the lock: safe because commit == 1 means p1 won't touch message.
        printf("%s", p->message);
        if(strcmp(p->message, "exit\n") == 0) {
            do_exit = 1;  // finish the handshake below first, then leave
        }

        // wakeup p1
        acquire(&p->lock);
        p->commit = 0;  // hand ownership back to p1
        release(&p->lock);

        // exit here
        if(do_exit)
            break;
    }
    // No shm_unlink: p1 (the creator) removes the name.
    return 0;
}