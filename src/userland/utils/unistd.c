/*
 * Copyright (c) 2022
 * Computer Science and Engineering, University of Dhaka
 * Credit: CSE Batch 25 (starter) and Prof. Mosaddek Tushar
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE UNIVERSITY OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include <stdint.h> // For uint32_t, uint16_t, etc.
#include <syscall_def.h>
#include <unistd.h>

static inline uint32_t do_syscall(uint32_t num, uint32_t p1, uint32_t p2, uint32_t p3)
{
    register uint32_t syscall_id __asm("r0") = num;
    register uint32_t param1 __asm("r1") = p1;
    register uint32_t param2 __asm("r2") = p2;
    register uint32_t param3 __asm("r3") = p3;

    __asm volatile("svc #0" : "+r"(syscall_id) : "r"(param1), "r"(param2), "r"(param3) : "memory");

    return syscall_id; // Result is stored in r0
}

ssize_t write(int fd, const void *buf, size_t count)
{
    return (ssize_t)do_syscall(SYS_write, (uint32_t)fd, (uint32_t)buf, (uint32_t)count);
}

ssize_t read(int fd, void *buf, size_t count)
{
    return (ssize_t)do_syscall(SYS_read, (uint32_t)fd, (uint32_t)buf, (uint32_t)count);
}

int getpid(void)
{
    return (int)do_syscall(SYS_getpid, 0, 0, 0);
}

uint32_t getSysTickTime(void)
{
    return do_syscall(SYS___time, 0, 0, 0);
}

int yield(void)
{
    return (int)do_syscall(SYS_yield, 0, 0, 0);
}

void exit(int status)
{
    do_syscall(SYS__exit, (uint32_t)status, 0, 0);
    while (1)
    {
    } // Should never return
}

int reboot(void)
{
    return (int)do_syscall(SYS_reboot, 0, 0, 0);
}
