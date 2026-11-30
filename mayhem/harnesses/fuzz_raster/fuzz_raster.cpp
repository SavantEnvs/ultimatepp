#include <Draw/Draw.h>
using namespace Upp;
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	StringStream ss(String((const char *)data, (int)size));
	Image m = StreamRaster::LoadAny(ss);
	return 0;
}
