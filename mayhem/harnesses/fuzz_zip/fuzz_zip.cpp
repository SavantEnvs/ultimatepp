#include <plugin/zip/zip.h>
using namespace Upp;
// ZIP archive reader (plugin/zip/UnZip.cpp + Core inflate): walk the central directory, extract entries.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	StringStream ss(String((const char *)data, (int)size));
	UnZip z(ss);
	int n = 0;
	while(z && n++ < 64) {
		if(z.GetLength() < (1 << 20))
			z.ReadFile();
		else
			z.SkipFile();
	}
	return 0;
}
