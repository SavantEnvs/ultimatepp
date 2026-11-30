#include <Core/Core.h>
#include <plugin/lz4/lz4.h>
#include <plugin/zstd/zstd.h>
#include <plugin/lzma/lzma.h>
#include <plugin/bz2/bz2.h>
using namespace Upp;
// U++ decompression front ends; the first byte selects the codec, the rest is the compressed stream.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	if(size < 1)
		return -1;
	String s((const char *)data + 1, (int)size - 1);
	switch(data[0] % 6) {
	case 0: ZDecompress(s); break;
	case 1: GZDecompress(s); break;
	case 2: LZ4Decompress(s); break;
	case 3: ZstdDecompress(s); break;
	case 4: LZMADecompress(s); break;
	case 5: BZ2Decompress(s); break;
	}
	return 0;
}
