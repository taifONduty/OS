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
#include <sys_clock.h>
#include <syscall.h>

volatile static uint32_t __mscount = 0U; // millisecond counter

/************************************************************************************
* __SysTick_init(uint32_t reload) 
* Function initialize the SysTick clock. The function with a weak attribute enables 
* redefining the function to change its characteristics whenever necessary.
**************************************************************************************/

void __SysTick_init(uint32_t reload)
{
    /* disable counter and reset current value */
    SYSTICK->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SYSTICK->VAL  = 0U;
    __mscount = 0U;

    /* Configure SysTick reload to generate 'reload' ticks per second using AHB clock */
    uint32_t ahb_clk_hz = __AHB_CLK();
    uint32_t load_value = (ahb_clk_hz / reload) - 1U ;
    
    if(load_value > SysTick_LOAD_RELOAD_Msk)
    {
        load_value = SysTick_LOAD_RELOAD_Msk;
    }
    SYSTICK->LOAD = load_value;
    /* enable interrupt and internal clock source, then enable counter */
    SYSTICK->CTRL |= (SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_CLKSOURCE_Msk);
    SYSTICK->CTRL |= SysTick_CTRL_ENABLE_Msk;
}
void SysTickIntDisable(void)
{
    SYSTICK->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
}

void SysTickIntEnable(void)
{
    SYSTICK->CTRL |= SysTick_CTRL_TICKINT_Msk;
}
/************************************************************************************
* __sysTick_enable(void) 
* The function enables the SysTick clock if already not enabled. 
* redefining the function to change its characteristics whenever necessary.
**************************************************************************************/
void __SysTick_enable(void)
{
    SYSTICK->CTRL |= SysTick_CTRL_ENABLE_Msk;
}
void __SysTick_disable(void)
{
    SYSTICK->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}
uint32_t __getSysTickCount(void)
{
    return SYSTICK->VAL;
}
/************************************************************************************
* __updateSysTick(uint32_t count) 
* Function reinitialize the SysTick clock. The function with a weak attribute enables 
* redefining the function to change its characteristics whenever necessary.
**************************************************************************************/

void __updateSysTick(uint32_t count)
{
    if(count == 0U)
    {
        return;
    }
    if(count > SysTick_LOAD_RELOAD_Msk)
    {
        count = SysTick_LOAD_RELOAD_Msk;
    }
    /* reinitialize with new reload count */
    SYSTICK->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SYSTICK->LOAD = count;
    SYSTICK->VAL  = 0U;
    __mscount = 0U;
    SYSTICK->CTRL |= SysTick_CTRL_ENABLE_Msk;
}

/************************************************************************************
* __getTime(void) 
* Function return the SysTick elapsed time from the begining or reinitialing. The function with a weak attribute enables 
* redefining the function to change its characteristics whenever necessary.
**************************************************************************************/

uint32_t __getTime(void)
{
    /* return elapsed time in milliseconds (truncated) */
    uint32_t ahb_per_ms = (__AHB_CLK() / 1000U);
    uint32_t partial_ms = 0U;
    if(ahb_per_ms != 0U)
    {
        partial_ms = (SYSTICK->LOAD - SYSTICK->VAL) / ahb_per_ms;
    }
    return (__mscount + partial_ms);
}
uint32_t __get__Second(void){
    return (__mscount / 1000U);
}
uint32_t __get__Minute(void){
    return (__mscount / 60000U);
}
uint32_t __get__Hour(void){
    return (__mscount / 3600000U);
}
void SysTick_Handler(void)
{
    __mscount++;
}

void __enable_fpu()
{
    SCB->CPACR |= ((0xFUL<<20));
}

uint8_t ms_delay(uint32_t delay)
{
    uint32_t start = __mscount;
    while(((uint32_t)(__mscount - start)) < delay)
    {
        __NOP();
    }
    return 0U;
}

uint32_t getmsTick(void)
{
    return __mscount;
}

uint32_t wait_until(uint32_t delay)
{
    uint32_t start = __mscount;
    while(((uint32_t)(__mscount - start)) < delay)
    {
        __NOP();
    }
    return (uint32_t)(__mscount - start);
}

void SYS_SLEEP_WFI(void)
{
    __WFI();
}
