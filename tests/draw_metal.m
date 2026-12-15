#import <AppKit/AppKit.h>
#include <draw/ganesh.h>
#include <gpusurface_macos.h>
#include <GLES3/gl3.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "Failed: %s\n", #expr); return 1; } } while (0)

int main(int argc, char **argv)
{
    @autoreleasepool {
        CHECK(argc == 2);
        [NSApplication sharedApplication];
        NSWindow *window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 64, 64)
            styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
        gp_metal_view *view = gp_metal_attach((__bridge void *)window.contentView);
        CHECK(view);
        void *layer = gp_metal_layer(view, 1, 64, 64);
        CHECK(layer);
        gp_device *device = NULL;
        gp_surface *surface = NULL;
        CHECK(gp_open(argv[1], &device) == GP_OK);
        CHECK(gp_attach(device, layer, &surface) == GP_OK);
        dr_gpu *gpu = dr_gpu_create(device);
        dr_context *draw = dr_create(NULL);
        CHECK(gpu && draw);
        CHECK(dr_gpu_begin(gpu, surface, draw, 64, 64, 1) == GP_OK);
        dr_fill(draw, 0, 0, 64, 64, 0xffff0000);
        CHECK(dr_gpu_finish(gpu, false) == GP_OK);
        CHECK(dr_gpu_drain(gpu, surface) == GP_OK);
        PFNGLBINDFRAMEBUFFERPROC bind = (PFNGLBINDFRAMEBUFFERPROC)gp_lookup(device, "glBindFramebuffer");
        PFNGLREADPIXELSPROC read_pixel = (PFNGLREADPIXELSPROC)gp_lookup(device, "glReadPixels");
        CHECK(bind && read_pixel);
        uint8_t pixel[4] = {0};
        bind(GL_FRAMEBUFFER, 0);
        read_pixel(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        printf("Metal RGBA: %u %u %u %u\n", pixel[0], pixel[1], pixel[2], pixel[3]);
        CHECK(pixel[0] == 255 && !pixel[1] && !pixel[2] && pixel[3] == 255);
        dr_destroy(draw);
        dr_gpu_destroy(gpu, surface);
        CHECK(gp_detach(surface) == GP_OK);
        CHECK(gp_close(device) == GP_OK);
        gp_metal_release(view);
        [window orderOut:nil];
    }
    return 0;
}
