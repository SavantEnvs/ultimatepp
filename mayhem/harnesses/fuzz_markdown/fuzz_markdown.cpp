#include <plugin/md/Markdown.h>
#include <RichText/RichText.h>
using namespace Upp;
// Markdown (plugin/md, MD4C) to QTF, then the QTF parser on the result.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	String q = MarkdownConverter().GitHubDialect().ToQtf(s);
	RichText t;
	ParseQTF(t, q);
	return 0;
}
