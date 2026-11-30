#include <Core/Core.h>
#include <Core/Rpc/Rpc.h>
using namespace Upp;
// XML-RPC parameter/value parser (Core/Rpc) on top of XmlParser.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	try {
		XmlParser p(s);
		ParseXmlRpcParams(p);
	}
	catch(XmlError) {}
	catch(ValueTypeError&) {}
	catch(ValueTypeMismatch) {}
	return 0;
}
