/*
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "riscv_hal.h"
#include "los_debug.h"
#include "soc.h"
#include "los_interrupt.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

VOID HalIrqDisable(UINT32 vector)
{
    (VOID)LOS_HwiDisable(vector);
}

VOID HalIrqEnable(UINT32 vector)
{
    (VOID)LOS_HwiEnable(vector);
}

VOID HalSetLocalInterPri(UINT32 interPriNum, UINT16 prior)
{
    (VOID)LOS_HwiSetPriority(interPriNum, (HWI_PRIOR_T)prior);
}

/* Board-level early setup hook, called by the arch reset_vector before
 * main(). Real-SoC boards do pin mux / clock / cache init here; this QEMU
 * virt board first clears .bss because QEMU loads the ELF directly with no
 * bootloader to zero-fill NOLOAD sections. Inline asm avoids the self-
 * bootstrap paradox a C loop would create (clearing .bss from C requires
 * the clearing code itself to have zero .bss dependency). */
VOID BoardConfig(VOID)
{
    __asm__ volatile (
        "la      t0, __bss_start\n"
        "la      t1, __bss_end\n"
        "1:\n"
        "sw      zero, 0(t0)\n"
        "addi    t0, t0, 4\n"
        "bgtu    t1, t0, 1b\n"
        ::: "t0", "t1", "memory"
    );
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
