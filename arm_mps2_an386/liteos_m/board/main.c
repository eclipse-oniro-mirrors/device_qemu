/*
 * Copyright (c) 2013-2019 Huawei Technologies Co., Ltd. All rights reserved.
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of
 *    conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list
 *    of conditions and the following disclaimer in the documentation and/or other materials
 *    provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used
 *    to endorse or promote products derived from this software without specific prior written
 *    permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifdef LOSCFG_KERNEL_CPPSUPPORT
#include "los_cppsupport.h"
#endif
#include "los_config.h"
#include "uart.h"
#include "los_debug.h"
#ifdef LOSCFG_NET_LWIP
#include "lan9118_eth_drv.h"
#endif
#include "los_task_pri.h"
#ifdef LOSCFG_SHELL_DMESG
#include "dmesg_pri.h"
#endif


unsigned int LosAppInit(VOID);
extern unsigned int LosShellInit(void);
/*****************************************************************************
 Function    : main
 Description : Main function entry
 Input       : None
 Output      : None
 Return      : None
 *****************************************************************************/
LITE_OS_SEC_TEXT_INIT int main(void)
{
    unsigned int ret;

#ifdef LOSCFG_KERNEL_HPL_TASK_LOCK_FREE
    OsSetMainTask();
    OsCurrTaskSet(OsGetMainTask());
#endif

    UartInit();

    ret = LOS_KernelInit();
    if (ret != LOS_OK) {
        printf("LiteOS kernel init failed! ERROR: 0x%x\n", ret);
        goto EXIT;
    }

#ifdef LOSCFG_KERNEL_CPPSUPPORT
    {
        extern char __init_array_start;
        extern char __init_array_end;
#ifdef LOSCFG_OBSOLETE_API
        ret = LOS_CppSystemInit((UINTPTR)&__init_array_start,
                                (UINTPTR)&__init_array_end);
#else
        ret = LOS_CppSystemInit((UINTPTR)&__init_array_start,
                                (UINTPTR)&__init_array_end, NO_SCATTER);
#endif
    }
#endif
#ifdef LOSCFG_SUPPORT_LITTLEFS
    LfsLowLevelInit();
#endif

    Uart0RxIrqRegister();

#ifdef LOSCFG_NET_LWIP
    NetInit();
#endif

#ifdef LOSCFG_USE_SHELL
#ifdef LOSCFG_SHELL_DMESG
    (VOID)OsDmesgInit();
#endif
    ret = LosShellInit();
    if (ret != LOS_OK) {
        printf("LosAppInit failed! ERROR: 0x%x\n", ret);
    }
#endif

    ret = LosAppInit();
    if (ret != LOS_OK) {
        printf("LosAppInit failed! ERROR: 0x%x\n", ret);
    }

    LOS_Start();

EXIT:
    while (1) {
        __asm volatile("wfi");
    }
}

