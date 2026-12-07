/*
 * STM32F1XX RCC (only reset and enable registers are implemented)
 *
 * Copyright (c) 2024  Obaid tanveer <obaidtanveer04@gmail.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef HW_STM32F1XX_RCC_H
#define HW_STM32F1XX_RCC_H

#include "hw/core/sysbus.h"
#include "qom/object.h"

#define STM32F1XX_RCC_CR 0x00
#define STM32F1XX_RCC_CFGR 0x04
#define STM32F1XX_RCC_CIR 0x08
#define STM32F1XX_RCC_APB1_RSTR 0x10
#define STM32F1XX_RCC_APB2_RSTR 0x0C

#define STM32F1XX_RCC_AHBENR 0x14

#define STM32F1XX_RCC_APB1_ENR 0x1C
#define STM32F1XX_RCC_APB2_ENR 0x18

#define STM32F1XX_RCC_BDCR 0x20
#define STM32F1XX_RCC_CSR 0x24

#define STM32F1XX_RCC_CFGR2 0x2C

#define STM32F1XX_RCC_NREGS ((STM32F1XX_RCC_CFGR2 >> 2) + 1)
#define STM32F1XX_RCC_PERIPHERAL_SIZE 0x400

/* 32 bits per reg, 3 AHB regs and 2 APB regs */
#define STM32F1XX_RCC_N_AHB_IRQS (32 * 3)
#define STM32F1XX_RCC_N_APB_IRQS (32 * 2)
#define STM32F1XX_RCC_NIRQS (STM32F1XX_RCC_N_AHB_IRQS + STM32F1XX_RCC_N_APB_IRQS)

#define STM32F1XX_RCC_GPIO_IRQ_OFFSET 0

#define TYPE_STM32F1XX_RCC "stm32f1xx.rcc"

typedef struct STM32F1xxRccState STM32F1xxRccState;

DECLARE_INSTANCE_CHECKER(STM32F1xxRccState, STM32F1XX_RCC, TYPE_STM32F1XX_RCC)

struct STM32F1xxRccState {
    SysBusDevice parent_obj;

    MemoryRegion mmio;

    uint32_t regs[STM32F1XX_RCC_NREGS];

};

#endif /* HW_STM32F1XX_RCC_H */
