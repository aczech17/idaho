#include "fadt.h"

void setup_fadt(FADT* fadt, Phys_addr fadt_addr)
{
    memset(fadt, 0, sizeof(FADT));

    u8* addr = (u8*)fadt_addr;

    memcpy(&fadt->length, (addr + 4), 4);
    if (fadt->length < 116)
        panic("Invalid FADT length.");


    memcpy(&fadt->checksum, (addr + 9), 1);

    u8 checksum = 0;
    for (u64 i = 0; i < fadt->length; ++i)
        checksum += addr[i];

    if (checksum != 0)
        panic("Bad FADT checksum.");

    memcpy(&fadt->dsdt, (addr + 40), 4);
    memcpy(&fadt->smi_cmd, (addr + 48), 4);
    memcpy(&fadt->acpi_enable, (addr + 52), 1);
    memcpy(&fadt->PM1a_CNT_BLK, (addr + 64), 4);
    memcpy(&fadt->PM1b_CNT_BLK, (addr + 68), 4);
    memcpy(&fadt->PM1_CNT_LEN, (addr + 89), 1);
    memcpy(&fadt->flags, (addr + 112), 4);

    fadt->reduced_acpi = (fadt->flags & (1 << 20)) != 0;


    if (fadt->length < 148)
        return;

    u64 x_dsdt;
    memcpy(&x_dsdt, (addr + 140), 8);

    if (x_dsdt != 0 && (x_dsdt >> 48) == 0)
    {
        fadt->x_dsdt = x_dsdt;
        fadt->x_dsdt_available = true;
    }
    else
    {
        fadt->x_dsdt = 0;
        fadt->x_dsdt_available = false;
    }

    if (fadt->length < 184)
        return;
    memcpy(&fadt->X_PM1a_CNT_BLK, (addr + 172), 12);

    if (fadt->length < 196)
        return;
    memcpy(&fadt->X_PM1b_CNT_BLK, (addr + 184), 12);



    if (fadt->length < 256)
        return;
    memcpy(&fadt->sleep_control_reg, (addr + 244), 12);


    if (fadt->length < 268)
        return;
    memcpy(&fadt->sleep_status_reg, (addr + 256), 12);
}
