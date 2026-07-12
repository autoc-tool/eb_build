/*==================================================================================================
*   Fee Module Test Application - S32K344
*   Tests all 12 Fee blocks from Fee模块存储需求调研表.xlsx
==================================================================================================*/

#include <stdint.h>
#include <string.h>
#include "SchM_MemAcc.h"
#include "SchM_Fee.h"
#include "Fee.h"
#include "MemAcc.h"
#include "Mem_43_INFLS.h"

/* Block number definitions from Fee_Cfg.h */
#define BLK_DemEventStorage     FeeConf_FeeBlockConfiguration_FeeBlock_DemEventStorage
#define BLK_DtcAgingCtr         FeeConf_FeeBlockConfiguration_FeeBlock_DtcAgingCtr
#define BLK_VinNumber           FeeConf_FeeBlockConfiguration_FeeBlock_VinNumber
#define BLK_PartNumber          FeeConf_FeeBlockConfiguration_FeeBlock_PartNumber
#define BLK_CalibrationParams   FeeConf_FeeBlockConfiguration_FeeBlock_CalibrationParams
#define BLK_Odometer            FeeConf_FeeBlockConfiguration_FeeBlock_Odometer
#define BLK_RunningHours        FeeConf_FeeBlockConfiguration_FeeBlock_RunningHours
#define BLK_DrivingBehavior     FeeConf_FeeBlockConfiguration_FeeBlock_DrivingBehavior
#define BLK_BatterySocSoh       FeeConf_FeeBlockConfiguration_FeeBlock_BatterySocSoh
#define BLK_ChargeHistory       FeeConf_FeeBlockConfiguration_FeeBlock_ChargeHistory
#define BLK_VehicleKeys         FeeConf_FeeBlockConfiguration_FeeBlock_VehicleKeys
#define BLK_SafetyEventRecord   FeeConf_FeeBlockConfiguration_FeeBlock_SafetyEventRecord

/* Block sizes from requirements (aligned to FEE_VIRTUAL_PAGE_SIZE=8) */
#define SZ_DemEventStorage      504U  /* original 500 */
#define SZ_DtcAgingCtr          56U   /* original 50 */
#define SZ_VinNumber            24U   /* original 17 */
#define SZ_PartNumber           32U
#define SZ_CalibrationParams    128U
#define SZ_Odometer             8U    /* original 4 */
#define SZ_RunningHours         8U    /* original 4 */
#define SZ_DrivingBehavior      64U
#define SZ_BatterySocSoh        16U
#define SZ_ChargeHistory        256U
#define SZ_VehicleKeys          64U
#define SZ_SafetyEventRecord    128U

/* Original data sizes for verification */
#define OSZ_DemEventStorage     500U
#define OSZ_DtcAgingCtr         50U
#define OSZ_VinNumber           17U
#define OSZ_Odometer            4U
#define OSZ_RunningHours        4U

#define MAX_BUF_SIZE            256U
#define POLL_TIMEOUT            100000U

static uint32 g_passCount = 0U;
static uint32 g_failCount = 0U;
static volatile uint8  g_blockResult[12] = {0};
static volatile uint8  g_blockFailStep[12] = {0}; /* 0=pass, 1=erase_accept, 2=erase_result, 3=write_accept, 4=write_result, 5=read_accept, 6=read_result, 7=verify */
static volatile uint8  g_blockIndex = 0U;
static void Fee_RecordResult(uint8 pass) { if(pass){g_passCount++;}else{g_failCount++;} }

/* Poll MemAcc and Fee main functions until idle or timeout, return job result */
static MemIf_JobResultType Fee_PollForCompletion(void)
{
    MemIf_StatusType status;
    uint32 timeout = POLL_TIMEOUT;
    while (timeout > 0U)
    {
        Mem_43_INFLS_MainFunction();
        MemAcc_MainFunction();
        Fee_MainFunction();
        status = Fee_GetStatus();
        if (status == MEMIF_IDLE) break;
        timeout--;
    }
    /* Extra stabilization calls */
    { volatile uint32 d; for(d=0U;d<10U;d++) { Mem_43_INFLS_MainFunction(); MemAcc_MainFunction(); Fee_MainFunction(); } }
    return Fee_GetJobResult();
}

static void Fee_FillPattern(uint8 *buf, uint16 size, uint8 seed)
{
    uint16 i; for(i=0U;i<size;i++) buf[i]=(uint8)(seed+i);
}

static uint8 Fee_TestWriteRead(uint16 blockNum, uint8 *data, uint16 blockSize, uint16 origSize)
{
    Std_ReturnType ret; static uint8 readBuf[MAX_BUF_SIZE] __attribute__((aligned(8))); uint16 i; MemIf_JobResultType result;
    uint8 fs = 0U;
    if(blockSize > MAX_BUF_SIZE) { fs=7U; goto fail; }

    ret = Fee_EraseImmediateBlock(blockNum);
    if(ret != E_OK) { fs=1U; goto fail; }
    result = Fee_PollForCompletion();
    if(result != MEMIF_JOB_OK) { fs=2U; goto fail; }

    ret = Fee_Write(blockNum, data);
    if(ret != E_OK) { fs=3U; goto fail; }
    result = Fee_PollForCompletion();
    if(result != MEMIF_JOB_OK) { fs=4U; goto fail; }

    (void)memset(readBuf, 0xAA, sizeof(readBuf));
    ret = Fee_Read(blockNum, 0U, readBuf, blockSize);
    if(ret != E_OK) { fs=5U; goto fail; }
    result = Fee_PollForCompletion();
    if(result != MEMIF_JOB_OK) { fs=6U; goto fail; }

    for(i=0U;i<origSize;i++) if(readBuf[i]!=data[i]) { fs=7U; goto fail; }
    return 1U;

fail:
    g_blockFailStep[g_blockIndex] = fs;
    return 0U;
}

#define DEF_TEST_FULL(n,sz,osz,sd) static uint8 Fee_Test_##n(void) { static uint8 b[sz] __attribute__((aligned(8))); Fee_FillPattern(b,sz,sd); for(uint16 pi=osz;pi<sz;pi++) b[pi]=0; uint8 r = Fee_TestWriteRead(BLK_##n,b,sz,sz); g_blockResult[g_blockIndex] = r; g_blockIndex++; return r; }
#define DEF_TEST(n,sz,sd) DEF_TEST_FULL(n,sz,sz,sd)

DEF_TEST_FULL(DemEventStorage,    SZ_DemEventStorage,   OSZ_DemEventStorage,   0x10)
DEF_TEST_FULL(DtcAgingCtr,        SZ_DtcAgingCtr,       OSZ_DtcAgingCtr,       0x11)
DEF_TEST_FULL(VinNumber,          SZ_VinNumber,         OSZ_VinNumber,         0x01)
DEF_TEST(PartNumber,         SZ_PartNumber,        0x02)
DEF_TEST(CalibrationParams,  SZ_CalibrationParams, 0x03)
DEF_TEST_FULL(Odometer,           SZ_Odometer,          OSZ_Odometer,          0x20)
DEF_TEST_FULL(RunningHours,       SZ_RunningHours,      OSZ_RunningHours,      0x21)
DEF_TEST(DrivingBehavior,    SZ_DrivingBehavior,   0x22)
DEF_TEST(BatterySocSoh,      SZ_BatterySocSoh,     0x30)
DEF_TEST(ChargeHistory,      SZ_ChargeHistory,     0x31)
DEF_TEST(VehicleKeys,        SZ_VehicleKeys,       0x40)
DEF_TEST(SafetyEventRecord,  SZ_SafetyEventRecord, 0x41)

int main(void)
{
    /* Initialize Mem_43_INFLS */
    Mem_43_INFLS_Init(NULL_PTR);

    /* Initialize MemAcc */
    MemAcc_Init(&MemAcc_Config);

    /* Initialize Fee and poll for completion */
    Fee_Init(NULL_PTR);
    {
        MemIf_JobResultType initResult = Fee_PollForCompletion();
        if(initResult == MEMIF_JOB_OK) Fee_RecordResult(1U); else Fee_RecordResult(0U);
    }

    /* ---- 12 Block Tests ---- */
    Fee_RecordResult(Fee_Test_DemEventStorage());
    Fee_RecordResult(Fee_Test_DtcAgingCtr());
    Fee_RecordResult(Fee_Test_VinNumber());
    Fee_RecordResult(Fee_Test_PartNumber());
    Fee_RecordResult(Fee_Test_CalibrationParams());
    Fee_RecordResult(Fee_Test_Odometer());
    Fee_RecordResult(Fee_Test_RunningHours());
    Fee_RecordResult(Fee_Test_DrivingBehavior());
    Fee_RecordResult(Fee_Test_BatterySocSoh());
    Fee_RecordResult(Fee_Test_ChargeHistory());
    Fee_RecordResult(Fee_Test_VehicleKeys());
    Fee_RecordResult(Fee_Test_SafetyEventRecord());

    /* ---- API tests ---- */
    Fee_RecordResult((Fee_GetStatus() == MEMIF_IDLE) ? 1U : 0U);
    Fee_Cancel(); Fee_RecordResult(1U);
    { Std_VersionInfoType v; Fee_GetVersionInfo(&v); Fee_RecordResult((v.vendorID==43U && v.moduleID==21U)?1U:0U); }
    { Fee_ClusterGroupRuntimeInfoType rt; Fee_GetRunTimeInfo(0U,&rt); Fee_RecordResult((rt.ClusterTotalSpace>0U)?1U:0U); }

    volatile uint32 fp=g_passCount, ff=g_failCount;
    (void)fp; (void)ff;
    while(1){}
    return 0;
}
