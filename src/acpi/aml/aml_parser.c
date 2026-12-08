#include "aml_parser.h"

void init_aml_parser(AML_Parser* aml_parser, u8* block_start, u64 block_size)
{
	memset(aml_parser, 0, sizeof(AML_Parser));

	aml_parser->block_start = block_start;
	aml_parser->block_end = block_start + block_size - 1;
	aml_parser->cursor = block_start;
}
