#include <Painter/Painter.h>
using namespace Upp;
// SVG parser + BufferPainter rasterizer (Painter/SvgParser.cpp, Render.cpp, Rasterizer, Stroker,
// Dasher, clipping, gradients). Renders onto a fixed 64x64 buffer through the public RenderSVG
// rather than RenderSVGImage: RenderSVGImage converts the Null bounding box of every unparsable
// input to int (UBSan float-cast-overflow, SvgParser.cpp:613), which would end almost every run.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	String s((const char *)data, (int)size);
	Rectf bb = GetSVGBoundingBox(s);
	ImageBuffer ib(64, 64);
	BufferPainter sw(ib);
	sw.Clear(White());
	if(!IsNull(bb) && bb.GetWidth() > 1e-3 && bb.GetHeight() > 1e-3 && bb.GetWidth() < 1e6 && bb.GetHeight() < 1e6) {
		sw.Scale(min(64 / bb.GetWidth(), 64 / bb.GetHeight()));
		sw.Translate(-bb.left, -bb.top);
	}
	RenderSVG(sw, s);
	return 0;
}
