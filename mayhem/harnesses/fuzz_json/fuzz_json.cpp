#include <Core/Core.h>
using namespace Upp;
// JSON parser (Core/JSON.cpp over CParser): parse, then re-encode.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	try {
		Value v = ParseJSON(s);
		if(!v.IsError())
			AsJSON(v, true);
	}
	catch(CParser::Error) {}
	catch(ValueTypeError&) {}
	return 0;
}
