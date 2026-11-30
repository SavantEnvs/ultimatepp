#include <Painter/Painter.h>
using namespace Upp;
// Binary-serialized Painting (Draw/Draw.h Painting::Serialize via Core/Stream.h LoadFromString),
// replayed into a BufferPainter (Painter/PaintPainting.cpp command decoding + the renderer).
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	Painting p;
	if(LoadFromString(p, s)) {
		ImageBuffer ib(64, 64);
		BufferPainter bp(ib);
		bp.Clear(White());
		bp.Paint(p);
	}
	return 0;
}
