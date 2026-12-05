#ifndef ACPI_RSDT_H
#define ACPI_RSDT_H

#include "../common.h"
#include "../memory/memory.h"
#include <stdbool.h>
#include "acpi_desc_header.h"

// Root/Extended system descriptor table
// Entries are u32 (root) or u64 (extended) based on signature
typedef struct
{
    ACPI_desc_header acpi_desc_header;

    u64 entries_count;
    bool is_extended;
    u8* entries;
}RSDT;

void setup_rsdt(RSDT* rsdt, u64 address);
Phys_addr get_rsdt_entry(const RSDT* rsdt, u64 index);

#endif // ACPI_RSDT_H
