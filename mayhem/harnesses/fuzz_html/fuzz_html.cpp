#include <RichText/RichText.h>
using namespace Upp;
// HTML importer (RichText/ParseHTML.cpp): build a RichText from HTML, then serialize it as QTF.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	RichText t = ParseTrivialHtml(s);
	AsQTF(t);
	return 0;
}
