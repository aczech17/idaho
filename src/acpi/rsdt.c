#include "rsdt.h"

void setup_rsdt(RSDT* rsdt, u64 address)
{
    memset((void*)rsdt, 0, sizeof(RSDT));

    setup_acpi_desc_header(&rsdt->acpi_desc_header, address);


    bool is_extended = false; // We don't want compiler warnings.
    if (memcmp(rsdt->acpi_desc_header.signature, "RSDT", 4) == 0)
        is_extended = false;
    else if (memcmp(rsdt->acpi_desc_header.signature, "XSDT", 4) == 0)
        is_extended = true;
    else
        panic("Bad RSDT/XSDT signature.");

    u32 length = rsdt->acpi_desc_header.length;

    if ((!is_extended && (length - 36) % 4 != 0) ||
        (is_extended && (length - 36) % 8 != 0))
            panic("Bad RSDT/XSDT entry count");

    rsdt->is_extended = is_extended;

    if (is_extended)
        rsdt->entries_count = (length - 36) / 8;
    else
        rsdt->entries_count = (length - 36) / 4;

    if (!check_acpi_table_checksum(address, length))
        panic("Bad RSDT/XSDT checksum.");

    rsdt->entries = (u8*)address + 36;
}

/**
 Formally it always returns u64, but it might actually be u32.
**/
Phys_addr get_rsdt_entry(const RSDT* rsdt, u64 index)
{
    if (rsdt->is_extended)
    {
        u64 value;
        memcpy(&value, rsdt->entries + 8 * index, 8);
        return value;
    }

    u32 value;
    memcpy(&value, rsdt->entries + 4 * index, 4);
    return (u64)value;
}
