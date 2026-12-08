#ifndef ACPI_DSDT_H
#define ACPI_DSDT_H

#include "acpi_desc_header.h"

typedef struct
{
	ACPI_desc_header acpi_desc_header;

	u8* aml_block;
}DSDT;

void setup_dsdt(DSDT* dsdt, Phys_addr dsdt_addr);

#endif // ACPI_DSDT_H
