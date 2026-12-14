#ifndef W25Q64_DATA_H
#define W25Q64_DATA_H

/*
 * Winbond W25Q64JV constants. Source: W25Q64JV datasheet, Winbond rev J
 * (2018-03-27); "pNN" = printed page number.
 * The chip is the 8 MB QSPI NOR flash soldered on the FK750M1-VBT6 dev kit
 * (QUADSPI bank 1: CLK PB2, NCS PB6, IO0 PD11, IO1 PD12).
 * No quad transfers: the peripheral does not claim IO2 or IO3. The flash
 * connections still exist on the board; check /WP and /HOLD before reuse.
 */

/* DEVICE MACROS (JEDEC ID, opcode 9Fh, p21) */
#define W25Q64_MANUFACTURER_ID   0xEFu /* Winbond */
#define W25Q64_MEMORY_TYPE_IQ    0x40u /* W25Q64JV-IQ/JQ */
#define W25Q64_MEMORY_TYPE_IM    0x70u /* W25Q64JV-IM/JM */
#define W25Q64_CAPACITY_ID       0x17u /* 64 Mbit */

/* MEMORY GEOMETRY */
#define W25Q64_FLASH_SIZE        (8u * 1024u * 1024u) /* 8 MB = 64 Mbit */
#define W25Q64_PAGE_SIZE         256u    /* largest single program */
#define W25Q64_SECTOR_SIZE       4096u   /* smallest erase */
#define W25Q64_BLOCK_SIZE        65536u  /* 64 KB block erase */

/* STATUS REGISTER 1 BITS (p13) */
#define W25Q64_SR1_BUSY          0x01u   /* erase/program in progress */
#define W25Q64_SR1_WEL           0x02u   /* write enable latch */

/*
 * TIMEOUTS (ms): datasheet MAX times plus margin (p64).
 * Datasheet typ/max: page program 0.4/3 ms, 4 KB sector erase 45/400 ms,
 * 64 KB block erase 150/2000 ms.
 */
#define W25Q64_CMD_TIMEOUT_MS            10u
#define W25Q64_PAGE_PROGRAM_TIMEOUT_MS   10u
#define W25Q64_SECTOR_ERASE_TIMEOUT_MS   600u
#define W25Q64_BLOCK_ERASE_TIMEOUT_MS    2500u

/* Before each operation, wait for anything still running (longest legal op = block erase).
   An idle chip answers on the first status read, so this costs microseconds normally. */
#define W25Q64_READY_TIMEOUT_MS          W25Q64_BLOCK_ERASE_TIMEOUT_MS

/* QUADSPI clock cycles between two status reads while auto-polling */
#define W25Q64_POLL_INTERVAL_CYCLES      0x10u

/* INSTRUCTIONS (all sent single-line, 24-bit addresses) */
typedef enum
{
    W25Q64_CMD_WRITE_ENABLE    = 0x06,
    W25Q64_CMD_READ_STATUS_1   = 0x05,
    W25Q64_CMD_READ_DATA       = 0x03, /* up to 50 MHz, no dummy cycles */
    W25Q64_CMD_PAGE_PROGRAM    = 0x02,
    W25Q64_CMD_SECTOR_ERASE    = 0x20, /* 4 KB */
    W25Q64_CMD_BLOCK_ERASE_64  = 0xD8, /* 64 KB */
    W25Q64_CMD_JEDEC_ID        = 0x9F,
} w25q64_cmd_t;

#endif /* W25Q64_DATA_H */
