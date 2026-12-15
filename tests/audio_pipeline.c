#include <audiohost.h>
#include <audiomix.h>
#include <stdatomic.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

typedef struct {
    am_mixer *mix;
    atomic_int result;
} pipeline;

static void render(void *user, float *output, uint32_t frames, uint32_t channels)
{
    pipeline *p = user;
    if (channels != 2 || am_render(p->mix, output, frames) != AM_OK) {
        atomic_store(&p->result, -1);
        return;
    }
    if (frames && atomic_load(&p->result) == 0)
        atomic_store(&p->result, output[0] > 0 && output[1] < 0 ? 1 : -1);
}

int main(void)
{
    const float pulse[] = {0.25f, -0.25f};
    pipeline p = {0};
    atomic_init(&p.result, 0);
    ah_host *host = NULL;
    am_voice voice;
    am_cue cue = {.pcm = pulse, .frames = 1, .gain = 1};
    const ah_format format = {48000, 2, 480};
    int ok = 0;
    if (am_create(48000, 2, 1, 1, &p.mix) != AM_OK) return 1;
    if (am_play(p.mix, cue, &voice) != AM_OK ||
        ah_create(AH_VIRTUAL, &host) != AH_OK ||
        ah_open(host, AH_DEFAULT, format, render, &p) != AH_OK ||
        ah_start(host) != AH_OK) goto done;
    for (unsigned i = 0; i < 200 && !atomic_load(&p.result); ++i) {
#ifdef _WIN32
        Sleep(10);
#else
        const struct timespec wait = {0, 10000000};
        nanosleep(&wait, NULL);
#endif
    }
    ok = ah_stop(host) == AH_OK && atomic_load(&p.result) == 1 && am_position(p.mix) > 0;
done:
    if (host) ah_destroy(host);
    am_destroy(p.mix);
    if (!ok) fprintf(stderr, "Virtual output did not render the stereo pulse\n");
    return ok ? 0 : 1;
}
