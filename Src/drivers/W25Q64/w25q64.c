#include <stdbool.h>
#include "stm32h7xx_hal.h"
#include "w25q64.h"
#include "w25q64_data.h"

#ifdef W25Q64_DEBUG
#include <stdio.h>
#endif

/* macro to return early if a w25q64 helper failed*/
#define W25Q64_CHECK(CALL)                                      \
    do {                                                        \
        w25q64_result_t status = (CALL);                        \
        if (status != W25Q64_SUCCESS) { return status; }        \
    } while (0)

/* STATIC FUNCTION DECLARATIONS */
static void w25q64_cmd_init(QSPI_CommandTypeDef *cmd, w25q64_cmd_t instruction);
static w25q64_result_t w25q64_hal_result(QSPI_HandleTypeDef *hqspi, HAL_StatusTypeDef hal_status);
static w25q64_result_t w25q64_wait_status(QSPI_HandleTypeDef *hqspi, uint8_t mask, uint8_t match, uint32_t timeout_ms);
static w25q64_result_t w25q64_wait_ready(QSPI_HandleTypeDef *hqspi);
static w25q64_result_t w25q64_check_id(QSPI_HandleTypeDef *hqspi);
static bool w25q64_range_ok(uint32_t addr, uint32_t len);
static w25q64_result_t w25q64_write_enable(QSPI_HandleTypeDef *hqspi);
static w25q64_result_t w25q64_program_page(QSPI_HandleTypeDef *hqspi, uint32_t addr, const uint8_t *data, uint32_t len);
static w25q64_result_t w25q64_erase(QSPI_HandleTypeDef *hqspi, w25q64_cmd_t instruction, uint32_t addr, uint32_t timeout_ms);

/* FUNCTION DEFINITIONS */
w25q64_result_t w25q64_init(QSPI_HandleTypeDef *hqspi)
{
    if (hqspi == NULL)
    {
        #ifdef W25Q64_DEBUG
        printf("[ERROR] [W25Q64] [INIT] QSPI handle is null.\n");
        #endif
        return W25Q64_ERROR;
    }

    /* After an MCU reset the chip may still be finishing an erase/program it
       started before, and a busy chip ignores the ID read (p13): wait first.
       No software reset (66h/99h): it only restores settings this driver never
       changes, and resetting during an erase can corrupt data (p58). */
    W25Q64_CHECK(w25q64_wait_ready(hqspi));
    return w25q64_check_id(hqspi);
}

w25q64_result_t w25q64_read(QSPI_HandleTypeDef *hqspi, uint32_t addr, uint8_t *data, uint32_t len)
{
    if (len == 0u)
    {
        return W25Q64_SUCCESS;
    }
    if (hqspi == NULL || data == NULL || !w25q64_range_ok(addr, len))
    {
        #ifdef W25Q64_DEBUG
        printf("[ERROR] [W25Q64] [READ] Bad argument (addr 0x%06lX, len %lu).\n", (unsigned long)addr, (unsigned long)len);
        #endif
        return W25Q64_ERROR;
    }

    /* A busy chip ignores the read (p13) and the data line returns garbage: wait first */
    W25Q64_CHECK(w25q64_wait_ready(hqspi));

    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, W25Q64_CMD_READ_DATA);
    cmd.AddressMode = QSPI_ADDRESS_1_LINE;
    cmd.Address = addr;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = len;

    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Command(hqspi, &cmd, W25Q64_CMD_TIMEOUT_MS)));
    return w25q64_hal_result(hqspi, HAL_QSPI_Receive(hqspi, data, W25Q64_CMD_TIMEOUT_MS + (len / 1024u)));
}

w25q64_result_t w25q64_write(QSPI_HandleTypeDef *hqspi, uint32_t addr, const uint8_t *data, uint32_t len)
{
    if (len == 0u)
    {
        return W25Q64_SUCCESS;
    }
    if (hqspi == NULL || data == NULL || !w25q64_range_ok(addr, len))
    {
        #ifdef W25Q64_DEBUG
        printf("[ERROR] [W25Q64] [WRITE] Bad argument (addr 0x%06lX, len %lu).\n", (unsigned long)addr, (unsigned long)len);
        #endif
        return W25Q64_ERROR;
    }

    /* A busy chip ignores Write Enable: finish anything still running first */
    W25Q64_CHECK(w25q64_wait_ready(hqspi));

    /* A Page Program that runs past its 256-byte page wraps to the start of the
       same page and overwrites it, so never let a chunk cross a page boundary. */
    while (len > 0u)
    {
        uint32_t page_room = W25Q64_PAGE_SIZE - (addr % W25Q64_PAGE_SIZE);
        uint32_t chunk = (len < page_room) ? len : page_room;

        W25Q64_CHECK(w25q64_program_page(hqspi, addr, data, chunk));

        addr += chunk;
        data += chunk;
        len -= chunk;
    }

    return W25Q64_SUCCESS;
}

w25q64_result_t w25q64_erase_sector(QSPI_HandleTypeDef *hqspi, uint32_t addr)
{
    if (hqspi == NULL || (addr % W25Q64_SECTOR_SIZE) != 0u || addr >= W25Q64_FLASH_SIZE)
    {
        #ifdef W25Q64_DEBUG
        printf("[ERROR] [W25Q64] [ERASE] Sector address 0x%06lX not 4 KB aligned or out of range.\n", (unsigned long)addr);
        #endif
        return W25Q64_ERROR;
    }

    return w25q64_erase(hqspi, W25Q64_CMD_SECTOR_ERASE, addr, W25Q64_SECTOR_ERASE_TIMEOUT_MS);
}

w25q64_result_t w25q64_erase_block(QSPI_HandleTypeDef *hqspi, uint32_t addr)
{
    if (hqspi == NULL || (addr % W25Q64_BLOCK_SIZE) != 0u || addr >= W25Q64_FLASH_SIZE)
    {
        #ifdef W25Q64_DEBUG
        printf("[ERROR] [W25Q64] [ERASE] Block address 0x%06lX not 64 KB aligned or out of range.\n", (unsigned long)addr);
        #endif
        return W25Q64_ERROR;
    }

    return w25q64_erase(hqspi, W25Q64_CMD_BLOCK_ERASE_64, addr, W25Q64_BLOCK_ERASE_TIMEOUT_MS);
}

w25q64_result_t w25q64_health(QSPI_HandleTypeDef *hqspi)
{
    if (hqspi == NULL)
    {
        return W25Q64_ERROR;
    }

    /* Short budget on purpose: a health check must never stall telemetry for seconds */
    W25Q64_CHECK(w25q64_wait_status(hqspi, W25Q64_SR1_BUSY, 0, W25Q64_CMD_TIMEOUT_MS));
    return w25q64_check_id(hqspi);
}

/* Fill every field so no stale stack data reaches the QSPI registers. */
static void w25q64_cmd_init(QSPI_CommandTypeDef *cmd, w25q64_cmd_t instruction)
{
    cmd->Instruction = (uint32_t)instruction;
    cmd->InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd->Address = 0;
    cmd->AddressSize = QSPI_ADDRESS_24_BITS;
    cmd->AddressMode = QSPI_ADDRESS_NONE;
    cmd->AlternateBytes = 0;
    cmd->AlternateBytesSize = QSPI_ALTERNATE_BYTES_8_BITS;
    cmd->AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd->DummyCycles = 0;
    cmd->DataMode = QSPI_DATA_NONE;
    cmd->NbData = 0;
    cmd->DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd->DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd->SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
}

/*
 * Convert a HAL status. On failure, un-jam the handle: after a HAL timeout it is
 * left in HAL_QSPI_STATE_ERROR and every later HAL_QSPI_* call returns HAL_BUSY.
 * HAL_QSPI_Abort() only acts on BUSY states (it ignores ERROR, see
 * stm32h7xx_hal_qspi.c v1.11.6), so mark the handle busy and let Abort stop
 * whatever the peripheral is still doing and return it to READY.
 */
static w25q64_result_t w25q64_hal_result(QSPI_HandleTypeDef *hqspi, HAL_StatusTypeDef hal_status)
{
    if (hal_status == HAL_OK)
    {
        return W25Q64_SUCCESS;
    }

    #ifdef W25Q64_DEBUG
    printf("[ERROR] [W25Q64] [QSPI] HAL status %d, error code 0x%lX (0x1 = timeout).\n", (int)hal_status, (unsigned long)hqspi->ErrorCode);
    #endif

    if (hqspi->State == HAL_QSPI_STATE_ERROR)
    {
        hqspi->State = HAL_QSPI_STATE_BUSY;
    }
    (void)HAL_QSPI_Abort(hqspi);
    return W25Q64_QSPI_FAIL;
}

/* Let the QSPI peripheral poll status register 1 until (SR1 & mask) == match. */
static w25q64_result_t w25q64_wait_status(QSPI_HandleTypeDef *hqspi, uint8_t mask, uint8_t match, uint32_t timeout_ms)
{
    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, W25Q64_CMD_READ_STATUS_1);
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 1;

    QSPI_AutoPollingTypeDef cfg;
    cfg.Match = match;
    cfg.Mask = mask;
    cfg.Interval = W25Q64_POLL_INTERVAL_CYCLES;
    cfg.StatusBytesSize = 1;
    cfg.MatchMode = QSPI_MATCH_MODE_AND;
    cfg.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;

    HAL_StatusTypeDef hal_status = HAL_QSPI_AutoPolling(hqspi, &cmd, &cfg, timeout_ms);

    #ifdef W25Q64_DEBUG
    if (hal_status != HAL_OK)
    {
        printf("[ERROR] [W25Q64] [WAIT] %s not seen within %lu ms.\n",
               (mask == W25Q64_SR1_WEL) ? "Write Enable latch" : "Chip ready", (unsigned long)timeout_ms);
    }
    #endif

    return w25q64_hal_result(hqspi, hal_status);
}

/* Wait until no erase/program is running (covers one left over after an MCU reset or an earlier error). */
static w25q64_result_t w25q64_wait_ready(QSPI_HandleTypeDef *hqspi)
{
    return w25q64_wait_status(hqspi, W25Q64_SR1_BUSY, 0, W25Q64_READY_TIMEOUT_MS);
}

/* Read the JEDEC ID (9Fh) and check it is EF 40 17 (IQ/JQ) or EF 70 17 (IM/JM), datasheet p21 */
static w25q64_result_t w25q64_check_id(QSPI_HandleTypeDef *hqspi)
{
    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, W25Q64_CMD_JEDEC_ID);
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 3;

    uint8_t id[3];
    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Command(hqspi, &cmd, W25Q64_CMD_TIMEOUT_MS)));
    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Receive(hqspi, id, W25Q64_CMD_TIMEOUT_MS)));

    #ifdef W25Q64_DEBUG
    printf("[DEBUG] [W25Q64] [ID] JEDEC ID %02X %02X %02X (expect EF 40 17).\n", id[0], id[1], id[2]);
    #endif

    bool type_ok = (id[1] == W25Q64_MEMORY_TYPE_IQ) || (id[1] == W25Q64_MEMORY_TYPE_IM);
    if (id[0] != W25Q64_MANUFACTURER_ID || !type_ok || id[2] != W25Q64_CAPACITY_ID)
    {
        return W25Q64_WRONG_DEVICE;
    }

    return W25Q64_SUCCESS;
}

/* True if [addr, addr + len) is inside the chip (written so addr + len cannot overflow). */
static bool w25q64_range_ok(uint32_t addr, uint32_t len)
{
    return (addr < W25Q64_FLASH_SIZE) && (len <= (W25Q64_FLASH_SIZE - addr));
}

/* Set the Write Enable Latch and confirm it stuck*/
static w25q64_result_t w25q64_write_enable(QSPI_HandleTypeDef *hqspi)
{
    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, W25Q64_CMD_WRITE_ENABLE);
    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Command(hqspi, &cmd, W25Q64_CMD_TIMEOUT_MS)));

    return w25q64_wait_status(hqspi, W25Q64_SR1_WEL, W25Q64_SR1_WEL, W25Q64_CMD_TIMEOUT_MS);
}

/* Program up to one page; the caller guarantees [addr, addr+len) stays inside one page. */
static w25q64_result_t w25q64_program_page(QSPI_HandleTypeDef *hqspi, uint32_t addr, const uint8_t *data, uint32_t len)
{
    W25Q64_CHECK(w25q64_write_enable(hqspi));

    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, W25Q64_CMD_PAGE_PROGRAM);
    cmd.AddressMode = QSPI_ADDRESS_1_LINE;
    cmd.Address = addr;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = len;

    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Command(hqspi, &cmd, W25Q64_CMD_TIMEOUT_MS)));
    /* HAL_QSPI_Transmit only reads the buffer; its parameter just isn't const */
    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Transmit(hqspi, (uint8_t *)data, W25Q64_CMD_TIMEOUT_MS)));

    return w25q64_wait_status(hqspi, W25Q64_SR1_BUSY, 0, W25Q64_PAGE_PROGRAM_TIMEOUT_MS);
}

static w25q64_result_t w25q64_erase(QSPI_HandleTypeDef *hqspi, w25q64_cmd_t instruction, uint32_t addr, uint32_t timeout_ms)
{
    W25Q64_CHECK(w25q64_wait_ready(hqspi));
    W25Q64_CHECK(w25q64_write_enable(hqspi));

    QSPI_CommandTypeDef cmd;
    w25q64_cmd_init(&cmd, instruction);
    cmd.AddressMode = QSPI_ADDRESS_1_LINE;
    cmd.Address = addr;

    W25Q64_CHECK(w25q64_hal_result(hqspi, HAL_QSPI_Command(hqspi, &cmd, W25Q64_CMD_TIMEOUT_MS)));

    return w25q64_wait_status(hqspi, W25Q64_SR1_BUSY, 0, timeout_ms);
}
