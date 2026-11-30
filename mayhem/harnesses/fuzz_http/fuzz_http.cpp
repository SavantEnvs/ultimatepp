#include <Core/Core.h>
using namespace Upp;
// HTTP-side text parsers in Core: request/response header (and SCGI) parsing, cookies, URLs,
// HTTP dates, URL/base64/quoted-printable decoding.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	HttpHeader h;
	if(h.Parse(s)) {
		h.GetCookie("a");
		h.GetContentLength();
	}
	HttpHeader h2;
	h2.ParseSCGI(s);
	UrlInfo u(s);
	HttpCookie c;
	c.Parse(s);
	ScanWwwTime(s);
	UrlDecode(s);
	Base64Decode(s);
	QPDecode(s);
	return 0;
}
