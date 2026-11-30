#include <Draw/Draw.h>
using namespace Upp;
// Packed image-list (.iml) data decoder (Draw/Iml.cpp): compressed and uncompressed forms.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	UnpackImlData(s);
	UnpackImlDataUncompressed(s);
	return 0;
}
