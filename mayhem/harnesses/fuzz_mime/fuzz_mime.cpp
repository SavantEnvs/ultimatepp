#include <Core/POP3/POP3.h>
using namespace Upp;
// MIME message parser (Core/POP3 InetMessage: headers, multipart nesting, body decoding).
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	InetMessage m;
	if(m.Read(s)) {
		for(int i = 0; i < m.GetCount(); i++)
			m[i].Decode();
		m.GetMessage();
	}
	return 0;
}
