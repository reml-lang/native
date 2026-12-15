#include <draw/draw.h>
#include <stdio.h>

int main(void)
{
    uint8_t pixels[40][160][4] = {0};
    tl_engine *fonts = tl_engine_create(NULL, 22);
    if (!fonts) return 1;
    tl_line *line = tl_line_create(fonts, "Reml", 4);
    dr_context *draw = dr_create(fonts);
    int ink = 0;
    if (line && draw && dr_begin(draw, &pixels[0][0][0], 160, 40, sizeof pixels[0], 0, 0, 1)) {
        dr_line(draw, line, 4, 28, 0xff4488cc, NULL, 0);
        dr_end(draw);
        for (int y = 0; y < 40; ++y)
            for (int x = 0; x < 160; ++x)
                ink += pixels[y][x][3] != 0;
    }
    if (draw) dr_destroy(draw);
    if (line) tl_line_destroy(line);
    tl_engine_destroy(fonts);
    printf("%d pixels covered by text\n", ink);
    return ink > 0 && ink < 160 * 40 ? 0 : 1;
}
