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

#include <sys_init.h>
#include <kstdio.h>
#include <kstring.h>
#include <kunistd.h> // Kernel version, not userland
#include <unistd.h>  // For write(), read() function prototypes

extern volatile uint16_t g_current_task_id;

// File descriptor constants (same as userland)
#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif
#ifndef STDOUT_FILENO
#define STDOUT_FILENO 1
#endif

// Helper to print message via write syscall
static void print_via_syscall(const char *message)
{
    write(STDOUT_FILENO, message, __strlen((uint8_t *)message));
}

// Helper to display status info
static void display_status(void)
{
    uint32_t current_time = getSysTickTime();
    int process_id = getpid();

    kprintf("[Time: %u ms | PID: %d]\r\n", current_time, process_id);
}

// Main kernel entry point
void kmain(void)
{
    // Initialize system
    __sys_init();

    // Set process ID
    g_current_task_id = 1000;
    kprintf("\r\n=== System Initialized ===\r\n");
    kprintf("Process ID: %d\r\n\r\n", g_current_task_id);

    // Demo: Test write() syscall
    print_via_syscall("Testing write() syscall...\r\n");
    display_status();

    // Interactive loop
    kprintf("\r\n=== Interactive Mode ===\r\n");
    kprintf("Type messages (type 'quit' to exit)\r\n\r\n");

    uint8_t user_input[256];
    uint32_t loop_count = 0;

    while (1)
    {
        loop_count++;

        // Prompt for input
        kprintf("Input #%u> ", loop_count);

        // Read user input via syscall
        kscanf("%s", user_input);

        // Check for quit command
        if (user_input[0] == 'q' && user_input[1] == 'u' &&
            user_input[2] == 'i' && user_input[3] == 't' && user_input[4] == '\0')
        {
            kprintf("\r\nExiting interactive mode...\r\n");
            break;
        }

        // Echo back using write() syscall
        kprintf("Echo> ");
        print_via_syscall((const char *)user_input);
        kprintf("\r\n");

        // Show status
        display_status();
    }

    // Test yield and exit
    kprintf("\r\nTesting yield()...\r\n");
    yield();

    kprintf("Testing exit()...\r\n");
    exit(0);

    while (1)
    {
    }
}
