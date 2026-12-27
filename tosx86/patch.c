/* PATCH.TOS: flat squares of known colours, to see what arrives (red, green, blue rows; 0 to 255 in steps of 32), then blends */
#include <stdio.h>
#include <mint/osbind.h>
#include <glide.h>
typedef struct { float x, y, r, g, b; } V;
static void quad(float x, float y, float w, float h, const float *c0, const float *c1)
{
	V a = { x, y, c0[0], c0[1], c0[2] }, b = { x + w, y, c1[0], c1[1], c1[2] }, c = { x + w, y + h, c1[0], c1[1], c1[2] }, d = { x, y + h, c0[0], c0[1], c0[2] };
	grDrawTriangle(&a, &b, &c); grDrawTriangle(&a, &c, &d);
}
int main(void)
{
	int i, k, f;
	grGlideInit(); grSstSelect(0);
	if (!grSstWinOpen(0, GR_RESOLUTION_640x480, GR_REFRESH_60Hz, GR_COLORFORMAT_ARGB, GR_ORIGIN_UPPER_LEFT, 2, 1)) return 1;
	grCoordinateSpace(GR_WINDOW_COORDS);
	grVertexLayout(GR_PARAM_XY, 0, GR_PARAM_ENABLE);
	grVertexLayout(GR_PARAM_RGB, 8, GR_PARAM_ENABLE);
	grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, FXFALSE);
	for (f = 0; f < 900; f++) {
		grBufferClear(0x00000000, 0, 0);
		for (k = 0; k < 3; k++)
			for (i = 0; i < 9; i++) {
				float c[3] = { 0, 0, 0 };
				c[k] = i == 8 ? 255 : i * 32;
				quad(10 + i * 68, 10 + k * 60, 60, 50, c, c);
			}
		for (k = 0; k < 3; k++) {
			float c0[3] = { 0, 0, 0 }, c1[3] = { 0, 0, 0 };
			c1[k] = 255;
			quad(10, 200 + k * 60, 600, 50, c0, c1);
		}
		grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, FXFALSE);
		for (k = 0; k < 3; k++) { float c[3] = { 0, 0, 0 }; grConstantColorValue(0xFF0000ul >> 8 * k); quad(10 + k * 100, 400, 90, 60, c, c); }
		grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, FXFALSE);
		grBufferSwap(1);
	}
	grGlideShutdown();
	return 0;
}
