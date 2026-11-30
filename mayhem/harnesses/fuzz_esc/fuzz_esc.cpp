#include <Esc/Esc.h>
using namespace Upp;
// Esc script interpreter: scan the input as a script with the standard library, run its main()
// under the interpreter's own operation limit.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	ArrayMap<String, EscValue> global;
	StdLib(global);
	try {
		Scan(global, s);
		if(global.Find("main") >= 0)
			Execute(global, "main", 50000);
	}
	catch(CParser::Error) {}
	return 0;
}
