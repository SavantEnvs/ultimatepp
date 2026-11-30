#include <RichText/RichText.h>
using namespace Upp;
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	RichText txt;
	if(ParseQTF(txt, ~s)) {
		AsQTF(txt);
	}
	return 0;
}
