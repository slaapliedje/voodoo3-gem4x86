/* TRI.TOS: a triangle that turns, its corners red, green and blue, by Glide 3. Any key ends it. */
#include <stdio.h>
#include <math.h>
#include <mint/osbind.h>
#include <glide.h>

typedef struct { float x, y, r, g, b; } V;

int main(void)
{
	GrContext_t c;
	FxI32 n = 0;
	long t0, frames = 0;
	float a = 0;
	int i;
	grGlideInit();
	printf("version %s\r\n", grGetString(GR_VERSION));
	printf("hardware %s\r\n", grGetString(GR_HARDWARE));
	grGet(GR_NUM_BOARDS, 4, &n);
	printf("boards %ld\r\n", (long)n);
	fflush(stdout);
	if (!n)
		return 1;
	grSstSelect(0);
	c = grSstWinOpen(0, GR_RESOLUTION_640x480, GR_REFRESH_60Hz, GR_COLORFORMAT_ARGB, GR_ORIGIN_UPPER_LEFT, 2, 1);
	if (!c) {
		printf("no window\r\n");
		return 1;
	}
	grCoordinateSpace(GR_WINDOW_COORDS);
	grVertexLayout(GR_PARAM_XY, 0, GR_PARAM_ENABLE);
	grVertexLayout(GR_PARAM_RGB, 8, GR_PARAM_ENABLE);
	grColorCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE, GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, FXFALSE);
	t0 = clock();
	while (!Cconis() && frames < 1500) {
		V v[3];
		for (i = 0; i < 3; i++) {
			float w = a + i * 2.0943951f;
			v[i].x = 320 + 200 * cos(w);
			v[i].y = 240 + 200 * sin(w);
			v[i].r = i == 0 ? 255 : 0;
			v[i].g = i == 1 ? 255 : 0;
			v[i].b = i == 2 ? 255 : 0;
		}
		grBufferClear(0x00201040, 0, 0);
		grDrawTriangle(&v[0], &v[1], &v[2]);
		grBufferSwap(1);
		a += 0.02f;
		frames++;
	}
	t0 = clock() - t0;
	grGlideShutdown();
	printf("%ld frames in %ld ms\r\n", frames, (long)(t0 * 1000 / CLOCKS_PER_SEC));
	return 0;
}
