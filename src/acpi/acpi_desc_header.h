#ifndef ACPI_ACPI_DESC_HEADER_H
#define ACPI_ACPI_DESC_HEADER_H

#include "../common.h"
#include "../memory/memory.h"
#include <stdbool.h>

typedef struct
{
	u8 signature[4];
	u32 length;
	u8 revision;
	u8 checksum;
	u8 oem_id[6];
	u8 oem_table_id[8];
	u32 oem_revision;
	u8 creator_id[4];
	u32 creator_revision;
}ACPI_desc_header;

void setup_acpi_desc_header(ACPI_desc_header* header, Phys_addr header_addr);
bool check_acpi_table_checksum(Phys_addr acpi_table_addr, u32 acpi_table_length);

#endif // ACPI_ACPI_DESC_HEADER_H
