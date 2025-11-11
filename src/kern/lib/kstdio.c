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
#include <stdarg.h>
#include <kstdio.h>
#include <sys_usart.h>
#include <UsartRingBuffer.h>
#include <kstring.h>
#include <float.h>
#include <system_config.h>

/**
 * first argument define the type of string to kprintf and kscanf,
 * %c for charater
 * %s for string,
 * %d for integer
 * %x hexadecimal
 * %o octal number
 * %f for floating point number
 */
// Simplified version of printf
void kprintf(char *format, ...)
{
	// write your code here
	char *tr;
	uint32_t i;
	uint8_t *str;
	va_list list;
	double dval;
	// uint32_t *intval;
	va_start(list, format);
	for (tr = format; *tr != '\0'; tr++)
	{
		while (*tr != '%' && *tr != '\0')
		{
			Uart_write(*tr, __CONSOLE);
			tr++;
		}
		if (*tr == '\0')
			break;
		tr++;
		switch (*tr)
		{
		case 'c':
			i = va_arg(list, int);
			Uart_write(i, __CONSOLE);
			break;
		case 'd':
			i = va_arg(list, int);
			if (i < 0)
			{
				Uart_write('-', __CONSOLE);
				i = -i;
			}
			Uart_sendstring((char *)convert(i, 10), __CONSOLE);
			break;
		case 'o':
			i = va_arg(list, int);
			if (i < 0)
			{
				Uart_write('-', __CONSOLE);
				i = -i;
			}
			Uart_sendstring((char *)convert(i, 8), __CONSOLE);
			break;
		case 'x':
			i = va_arg(list, int);
			/*if(i<0)
			{
				Uart_write('-',__CONSOLE);
				i=-i;
			}*/
			Uart_sendstring((char *)convertu32(i, 16), __CONSOLE);
			break;
		case 'u':
			i = va_arg(list, unsigned int);
			Uart_sendstring((char *)convertu32(i, 10), __CONSOLE);
			break;
		case 's':
			str = va_arg(list, uint8_t *);
			Uart_sendstring((char *)str, __CONSOLE);
			break;
		case 'f':
			dval = va_arg(list, double);
			Uart_sendstring((char *)float2str(dval), __CONSOLE);
			break;
		default:
			break;
		}
	}
	va_end(list);
}

void putstr(const uint8_t *str, size_t size)
{
	for (uint32_t i = 0; i < size; i++)
	{
		Uart_write(str[i], __CONSOLE);
	}
}

// Simplified input reader with echo - different structure from src/
uint32_t read_string_syscall(uint8_t *buffer, size_t buffer_size)
{
	if (!buffer || buffer_size == 0)
	{
		return 0;
	}

	uint32_t index = 0;
	uint32_t max_index = buffer_size - 1; // Leave room for null terminator

	while (1)
	{
		// Wait for character from UART
		while (IsDataAvailable(__CONSOLE) <= 0)
		{
		}

		int character = Uart_read(__CONSOLE);
		if (character < 0)
			continue; // No data yet

		uint8_t ch = (uint8_t)character;

		// Handle Enter key
		if (ch == '\r' || ch == '\n')
		{
			Uart_write('\r', __CONSOLE);
			Uart_write('\n', __CONSOLE);
			buffer[index] = '\0';
			return index;
		}

		// Handle Backspace
		if (ch == 0x08 || ch == 0x7F)
		{
			if (index > 0)
			{
				index--;
				Uart_write('\b', __CONSOLE); // Move cursor back
				Uart_write(' ', __CONSOLE);	 // Erase character
				Uart_write('\b', __CONSOLE); // Move cursor back again
			}
			continue;
		}

		// Handle normal character
		if (index < max_index)
		{
			buffer[index] = ch;
			index++;
			Uart_write(ch, __CONSOLE); // Echo character
		}
	}
}

// Refactored scanf - simpler implementation
void kscanf(char *format, ...)
{
	va_list args;
	va_start(args, format);

	uint8_t input_buffer[512];

	for (char *fmt_ptr = format; *fmt_ptr; fmt_ptr++)
	{
		if (*fmt_ptr != '%')
			continue;

		fmt_ptr++; // Move past '%'

		switch (*fmt_ptr)
		{
		case 'c':
		{ // Single character
			while (!IsDataAvailable(__CONSOLE))
			{
			}
			uint8_t ch = (uint8_t)Uart_read(__CONSOLE);
			Uart_write(ch, __CONSOLE); // Echo
			*(uint8_t *)va_arg(args, uint8_t *) = ch;
			break;
		}

		case 's':
		{ // String input
			read_string_syscall(input_buffer, sizeof(input_buffer));
			uint8_t *dest = va_arg(args, uint8_t *);
			uint32_t i = 0;
			while (input_buffer[i])
			{
				dest[i] = input_buffer[i];
				i++;
			}
			dest[i] = '\0';
			break;
		}

		case 'd':
		{ // Decimal integer
			read_string_syscall(input_buffer, sizeof(input_buffer));
			*(int *)va_arg(args, int *) = __str_to_num(input_buffer, 10);
			break;
		}

		case 'x':
		{ // Hexadecimal
			read_string_syscall(input_buffer, sizeof(input_buffer));
			*(int *)va_arg(args, int *) = __str_to_num(input_buffer, 16);
			break;
		}

		case 'o':
		{ // Octal
			read_string_syscall(input_buffer, sizeof(input_buffer));
			*(int *)va_arg(args, int *) = __str_to_num(input_buffer, 8);
			break;
		}

		case 'f':
		{ // Float
			read_string_syscall(input_buffer, sizeof(input_buffer));
			*(float *)va_arg(args, float *) = str2float(input_buffer);
			break;
		}
		}
	}

	va_end(args);
}
