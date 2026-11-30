#include <plugin/dbf/dbf.h>
#include <stdlib.h>
#include <unistd.h>
using namespace Upp;
// dBase table reader (plugin/dbf/dbf.cpp: header, field descriptors, records). DbfStream only opens
// files by name, so each input is written to a fresh temp file under $TMPDIR and removed afterwards.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	const char *tmp = getenv("TMPDIR");
	String tmpl = String(tmp && *tmp ? tmp : "/tmp") + "/fuzz_dbf_XXXXXX";
	Buffer<char> buf(tmpl.GetLength() + 1);
	memcpy(buf, ~tmpl, tmpl.GetLength() + 1);
	int fd = mkstemp(buf);
	if(fd < 0)
		return 0;
	if(write(fd, data, size) != (ssize_t)size) {
		close(fd);
		unlink(buf);
		return 0;
	}
	close(fd);
	String path(buf);
	{
		DbfStream d;
		if(d.Open(path)) {
			int n = min(d.GetRowCount(), 1000);
			for(int r = 0; r < n; r++)
				d.FetchRow(r);
		}
	}
	unlink(path);
	return 0;
}
