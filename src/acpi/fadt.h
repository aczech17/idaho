#ifndef ACPI_FADT_H
#define ACPI_FADT_H

#include "../common.h"
#include "../memory/memory.h"
#include "acpi_desc_header.h"
#include <stdbool.h>

typedef struct
{
    ACPI_desc_header acpi_desc_header;

    u32 dsdt;
    bool x_dsdt_available;
    u64 x_dsdt;

    u32 flags;
    bool reduced_acpi;

    u32 PM1a_CNT_BLK;
    u32 PM1b_CNT_BLK;
    u8 PM1_CNT_LEN;
    u8 X_PM1a_CNT_BLK[12];
    u8 X_PM1b_CNT_BLK[12];

    u32 smi_cmd;
    u8 acpi_enable;

    u8 sleep_control_reg[12];
    u8 sleep_status_reg[12];
}FADT;

void setup_fadt(FADT*, Phys_addr fadt_addr);

#endif // ACPI_FADT_H
