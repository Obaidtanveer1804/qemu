/*
 * STM32 RCC (only reset and enable registers are implemented)
 *
 * Copyright (c) 2024 Román Cárdenas <rcardenas.rod@gmail.com>
 * Copyright (c) 2024 Obaid Tanveer <obaidtanveer04@gmail.com>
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
#include "qemu/osdep.h"
#include "qemu/log.h"
#include "trace.h"
#include "migration/vmstate.h"
#include "qemu/bitops.h"
#include "hw/misc/stm32f1xx_rcc.h"

static void stm32f1xx_rcc_reset(DeviceState *dev)
{
    STM32F1xxRccState *s = STM32F1XX_RCC(dev);

    for (int i = 0; i < STM32F1XX_RCC_NREGS; i++) {
        s->regs[i] = 0;
    }

    s->regs[STM32F1XX_RCC_CR >> 2] = 0x00000083;
    s->regs[STM32F1XX_RCC_AHBENR >> 2] = 0x00000014;
    s->regs[STM32F1XX_RCC_CSR >> 2 ] = 0x0C000000;
}

static uint64_t stm32f1xx_rcc_read(void *opaque, hwaddr addr, unsigned int size)
{
    STM32F1xxRccState *s = STM32F1XX_RCC(opaque);

    uint32_t value = 0;
    if (addr > STM32F1XX_RCC_CFGR2) {
        qemu_log_mask(LOG_GUEST_ERROR, "%s: Bad offset 0x%"HWADDR_PRIx"\n",
                      __func__, addr);
    } else {
        value = s->regs[addr >> 2];
    }
    trace_stm32f1xx_rcc_read(addr, value);
    return value;
}

static void stm32f1xx_rcc_write(void *opaque, hwaddr addr,
                                uint64_t val64, unsigned int size)
{
    STM32F1xxRccState *s = STM32F1XX_RCC(opaque);
    uint32_t value = val64;
    trace_stm32f1xx_rcc_write(addr, value);

    if (addr > STM32F1XX_RCC_CFGR2) {
        qemu_log_mask(LOG_GUEST_ERROR, "%s: Bad offset 0x%"HWADDR_PRIx"\n",
                      __func__, addr);
        return;
    }

    switch (addr) {
    case STM32F1XX_RCC_CR:
        /*
         * Oscillators become ready immediately in QEMU.
         * Mirror enable bits into ready bits. See RM0041 7.3.1.
         */
        value = deposit32(value, 1, 1, extract32(value, 0, 1));
        value = deposit32(value, 17, 1, extract32(value, 16, 1));
        value = deposit32(value, 25, 1, extract32(value, 24, 1));
        s->regs[addr >> 2] = value;
        return;
    case STM32F1XX_RCC_CFGR:
        /*
         * System clock switching is instantaneous in QEMU.
         * Mirror SW[1:0] into SWS[3:2]. See RM0041 7.3.3.
         */
        value = deposit32(value, 2, 2, extract32(value, 0, 2));
        s->regs[addr >> 2] = value;
        return;
    default:
        s->regs[addr >> 2] = value;
    }
}

static const MemoryRegionOps stm32f1xx_rcc_ops = {
    .read = stm32f1xx_rcc_read,
    .write = stm32f1xx_rcc_write,
    .endianness = DEVICE_NATIVE_ENDIAN,
};

static void stm32f1xx_rcc_init(Object *obj)
{
    STM32F1xxRccState *s = STM32F1XX_RCC(obj);

    memory_region_init_io(&s->mmio, obj, &stm32f1xx_rcc_ops, s,
                          TYPE_STM32F1XX_RCC, STM32F1XX_RCC_PERIPHERAL_SIZE);
    sysbus_init_mmio(SYS_BUS_DEVICE(obj), &s->mmio);
}
static const VMStateDescription vmstate_stm32f1xx_rcc = {
    .name = TYPE_STM32F1XX_RCC,
    .version_id = 1,
    .minimum_version_id = 1,
    .fields = (const VMStateField[]) {
        VMSTATE_UINT32_ARRAY(regs, STM32F1xxRccState, STM32F1XX_RCC_NREGS),
        VMSTATE_END_OF_LIST()
    }
};

static void stm32f1xx_rcc_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->vmsd = &vmstate_stm32f1xx_rcc;
    device_class_set_legacy_reset(dc, stm32f1xx_rcc_reset);
}

static const TypeInfo stm32f1xx_rcc_info = {
    .name          = TYPE_STM32F1XX_RCC,
    .parent        = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(STM32F1xxRccState),
    .instance_init = stm32f1xx_rcc_init,
    .class_init    = stm32f1xx_rcc_class_init,
};

static void stm32f1xx_rcc_register_types(void)
{
    type_register_static(&stm32f1xx_rcc_info);
}

type_init(stm32f1xx_rcc_register_types)
