#include "acpi_desc_header.h"

void setup_acpi_desc_header(ACPI_desc_header* header, Phys_addr header_addr)
{
	u8* addr = (u8*)header_addr;

	memcpy(header->signature, addr, 4);
	memcpy(&header->length, addr + 4, 4);

	if (header->length < 36)
		panic("Bad ACPI header length.");

	memcpy(&header->revision, addr + 8, 1);
	memcpy(&header->checksum, addr + 9, 1);
	memcpy(&header->oem_id, addr + 10, 6);
	memcpy(&header->oem_table_id, addr + 16, 8);
	memcpy(&header->oem_revision, addr + 24, 4);
	memcpy(&header->creator_id, addr + 28, 4);
	memcpy(&header->creator_revision, addr + 32, 4);
}

bool check_acpi_table_checksum(Phys_addr acpi_table_addr, u32 acpi_table_length)
{
	u8* addr = (u8*)acpi_table_addr;

	u8 checksum = 0;
	for (u32 i = 0; i < acpi_table_length; ++i)
		checksum += addr[i];

	return checksum == 0;
}
