#ifndef ACPI_AML_AML_PARSER_H
#define ACPI_AML_AML_PARSER_H

#include "../../common.h"

#define MAX_SCOPE_DEPTH 16

typedef struct
{
	u8* block_start;
	u8* block_end;	// the last byte
	u8* cursor;

	char current_scope[MAX_SCOPE_DEPTH][4];
	u8 scope_depth;
}AML_Parser;

void init_aml_parser(AML_Parser* aml_parser, u8* block_start, u64 block_size);

#endif // ACPI_AML_AML_PARSER_H
