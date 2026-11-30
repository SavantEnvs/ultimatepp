#include <Core/Core.h>
using namespace Upp;
// XML parser (Core/XML.cpp): parse into an XmlNode tree, then serialize it back.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	try {
		XmlNode n = ParseXML(s);
		AsXML(n);
	}
	catch(XmlError) {}
	return 0;
}
