/* ************************************************************************* */
/* *                       Decompiled code via GHIDRA                      * */
/* ************************************************************************* */

// /* Function: clear_stdin. Address: 08048634 */

// void clear_stdin(void)

// {
//   int iVar1;
  
//   do {
//     iVar1 = getchar();
//     if ((char)iVar1 == '\n') {
//       return;
//     }
//   } while ((char)iVar1 != -1);
//   return;
// }


// /* Function: get_unum. Address: 08048657 */

// undefined4 get_unum(void)

// {
//   undefined4 local_10 [3];
  
//   local_10[0] = 0;
//   fflush(stdout);
//   __isoc99_scanf(&DAT_08048900,local_10);
//   clear_stdin();
//   return local_10[0];
// }


// /* Function: prog_timeout. Address: 0804868f */

// void prog_timeout(void)

// {
//   code *pcVar1;
  
//   pcVar1 = (code *)swi(0x80);
//   (*pcVar1)();
//   return;
// }


// /* Function: enable_timeout_cons. Address: 080486a0 */

// void enable_timeout_cons(void)

// {
//   signal(0xe,prog_timeout);
//   alarm(0x3c);
//   return;
// }


// /* Function: main. Address: 080486c8 */

// undefined4 main(void)

// {
//   int iVar1;
//   char *pcVar2;
//   byte bVar3;
//   uint local_a4;
//   char local_a0 [128];
//   uint local_20;
//   uint local_1c;
//   long local_18;
//   int local_14;
  
//   bVar3 = 0;
//   local_14 = fork();
//   pcVar2 = local_a0;
//   for (iVar1 = 0x20; iVar1 != 0; iVar1 = iVar1 + -1) {
//     pcVar2[0] = '\0';
//     pcVar2[1] = '\0';
//     pcVar2[2] = '\0';
//     pcVar2[3] = '\0';
//     pcVar2 = pcVar2 + ((uint)bVar3 * -2 + 1) * 4;
//   }
//   local_18 = 0;
//   local_a4 = 0;
//   if (local_14 == 0) {
//     prctl(1,1);
//     ptrace(PTRACE_TRACEME,0,0,0);
//     puts("Give me some shellcode, k");
//     gets(local_a0);
//   }
//   else {
//     do {
//       wait(&local_a4);
//       local_20 = local_a4;
//       if (((local_a4 & 0x7f) == 0) ||
//          (local_1c = local_a4, '\0' < (char)(((byte)local_a4 & 0x7f) + 1) >> 1)) {
//         puts("child is exiting...");
//         return 0;
//       }
//       local_18 = ptrace(PTRACE_PEEKUSER,local_14,0x2c,0);
//     } while (local_18 != 0xb);
//     puts("no exec() for you");
//     kill(local_14,9);
//   }
//   return 0;
// }

/* ************************************************************************* */
/* *                      Manually reconstructed code                      * */
/* ************************************************************************* */

#undef __x86_64__

#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/ptrace.h>
#include <signal.h>
#include <sys/wait.h>
#include <linux/prctl.h>
#include <sys/prctl.h>
#include <sys/reg.h>
#include <sys/syscall.h>

/* Function: clear_stdin. Address: 08048634 */

void    clear_stdin(void) {
    char    c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/* Function: get_unum. Address: 08048657 */

unsigned int    get_unum(void) {
    unsigned int  unum;

    unum = 0;
    fflush(stdout);
    scanf("%u", &unum);
    clear_stdin();
    return unum;
}

/* Function: prog_timeout. Address: 0804868f */

void    prog_timeout(void) {
    exit(1);
}

/* Function: enable_timeout_cons. Address: 080486a0 */

void enable_timeout_cons(void) {
    signal(14, prog_timeout);
    alarm(60);
    return;
}

/* Function: main. Address: 080486c8 */

int main(void) {
    char    buffer[128];
    int     status;
    long    syscall_nbr;
    pid_t   pid;

    pid = fork();
    memset(buffer, 0, sizeof(buffer));

    syscall_nbr = 0;
    status = 0;

    if (pid == 0) { /** Child Process */
        /**
         * `PR_SET_PDEATHSIG` sets the parent's death signal to `SIGHUP`.
         * When this process' parent dies, it receives the configured signal.
         * (cf. https://man7.org/linux/man-pages/man2/PR_SET_PDEATHSIG.2const.html)
        */
        prctl(PR_SET_PDEATHSIG, SIGHUP);
        /**
         * `PTRACE_TRACEME` makes the parent the tracer of this process.
         * On "trace worthy" events, the kernel pauses the child process.
         * The parent process can wait for the child's state changes (`stopped`, `continued`, `terminated`).
         * While the child is stopped, the parent can inspect it or modify its registers and memory.
         * The `stopped` state change is the one reporting these pauses.
         * (cf. https://man7.org/linux/man-pages/man2/ptrace.2.html)
         * 
         * Note: because a process can only have one tracer.
         *   if GDB already traces the child when it reaches this line,
         *   this call fails with `EPERM` and the parent never becomes its tracer.
        */
        ptrace(PTRACE_TRACEME, 0, 0, 0);
        /** From here on is a simple use of depreciated function allowing a buffer overflow. */
        puts("Give me some shellcode, k");
        gets(buffer);
    } else { /** Parent process */
        do {
            /** Waits for any child's state change (`stopped`, `continued`, `terminated`). */
            wait(&status);
            /** If the child was terminated normally (`WIFEXITED()`) or by a signal (`WIFSIGNALED()`) */
            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                puts("child is exiting...");
                return 0;
            }
            /**
             * The kernel keeps a record for each process, in which it tracks its state (such as its registers).
             * It is used, for example, on syscalls, where it temporarily stores the state of the process when entering kernel space and restores it when going back to user space.
             * On i386 syscalls, the syscall number is also kept in the `ORIG_EAX` slot, which `PTRACE_PEEKUSER` reads here, trying to detect a execve call.
             *
             * (cf. https://man7.org/linux/man-pages/man2/ptrace.2.html)
            */
            syscall_nbr = ptrace(PTRACE_PEEKUSER, pid, sizeof(long) * ORIG_EAX, 0);
        } while (syscall_nbr != SYS_execve);

        puts("no exec() for you");
        kill(pid, SIGKILL);
    }

    return 0;
}
