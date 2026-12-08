#include "dsdt.h"
#include "../memory/page_table.h"

void setup_dsdt(DSDT* dsdt, Phys_addr dsdt_addr)
{
	// Identity map two pages so we have access to the ACPI header.
	// One page is not always sufficient, because the header could be on the border of 2 pages.
	Phys_addr page0_addr = (dsdt_addr & ~0xFFF);
	Phys_addr page1_addr = (dsdt_addr & ~0xFFF) + 1 * FRAME_SIZE;
	map_address(page0_addr, page0_addr, 0);
	map_address(page1_addr, page1_addr, 0);

	setup_acpi_desc_header(&dsdt->acpi_desc_header, dsdt_addr);
	u32 length = dsdt->acpi_desc_header.length;
	if (length < 36)
		panic("DSDT length too small.");

	u8* signature = dsdt->acpi_desc_header.signature;
	if (memcmp(signature, "DSDT", 4) != 0)
		panic("Bad DSDT signature.");


	u64 offset = dsdt_addr & 0xFFF;
	u64 pages_to_map = (length + offset + FRAME_SIZE - 1) / FRAME_SIZE;

	// Start from page 2, because page 0 and 1 are already mapped.
	for (u64 page = 2; page < pages_to_map; ++page)
	{
		Phys_addr page_addr = (dsdt_addr & ~0xFFF) + page * FRAME_SIZE;
		map_address(page_addr, page_addr, 0);
	}

	if (!check_acpi_table_checksum(dsdt_addr, length))
		panic("Bad DSDT checksum.");

	dsdt->aml_block = (u8*)(dsdt_addr + 36);
}
