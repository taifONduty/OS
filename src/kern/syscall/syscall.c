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

#include <cm4.h>
#include <errno.h>
#include <kunistd.h>
#include <kstdio.h>
#include <syscall.h>
#include <syscall_def.h>
#include <sys_usart.h>
#include <system_config.h>
#include <UsartRingBuffer.h>

// Global process ID
volatile uint16_t g_current_task_id = 0;

// Helper: Write bytes to console
static uint32_t sys_write_handler(int descriptor, const void *buffer, uint32_t length)
{
	if (descriptor != STDOUT_FILENO || !buffer || length == 0)
	{
		return 0;
	}
	const uint8_t *data = (const uint8_t *)buffer;
	uint32_t written = 0;
	while (written < length)
	{
		Uart_write(data[written], __CONSOLE);
		written++;
	}
	return written;
}

// Helper: Read bytes from console with echo
static uint32_t sys_read_handler(int descriptor, void *buffer, uint32_t length)
{
	if (descriptor != STDIN_FILENO || !buffer || length == 0)
	{
		return 0;
	}
	return read_string_syscall((uint8_t *)buffer, (length > 256 ? 256 : length));
}

// Helper: Get current process ID
static uint32_t sys_getpid_handler(void)
{
	return (uint32_t)g_current_task_id;
}

// Helper: Get system uptime in milliseconds
static uint32_t sys_gettime_handler(void)
{
	return __getTime();
}

// Helper: Yield CPU (trigger scheduler)
static uint32_t sys_yield_handler(void)
{
	SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
	return 0;
}

// Helper: Exit process
static uint32_t sys_exit_handler(void)
{
	SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
	return 0;
}

// Helper: Reboot system
static uint32_t sys_reboot_handler(void)
{
	__NVIC_SystemReset();
	return 0; // Never reached
}

// syscall dispatcher
uint32_t syscall_dispatch(uint16_t syscall_number, uint32_t arg1,
						  uint32_t arg2, uint32_t arg3)
{
	if (syscall_number == SYS_write)
	{
		return sys_write_handler((int)arg1, (const void *)arg2, arg3);
	}
	if (syscall_number == SYS_read)
	{
		return sys_read_handler((int)arg1, (void *)arg2, arg3);
	}
	if (syscall_number == SYS_getpid)
	{
		return sys_getpid_handler();
	}
	if (syscall_number == SYS___time)
	{
		return sys_gettime_handler();
	}
	if (syscall_number == SYS_yield)
	{
		return sys_yield_handler();
	}
	if (syscall_number == SYS__exit)
	{
		return sys_exit_handler();
	}
	if (syscall_number == SYS_reboot)
	{
		return sys_reboot_handler();
	}

	// Unknown syscall
	return (uint32_t)ENOSYS;
}
