#include <ime/ime_macos.h>
#include <libcocoa/windows.h>
#include <windowhost/macos_input.h>
#include <stdio.h>

#define CHECK(call) do { if (!(call)) { fprintf(stderr, "Failed: %s\n", #call); return 1; } } while (0)

/* Bind a read-only, empty document to a real window without typing into it. */
static ime_result document(void *user, ime_document_info *out)
{
    (void)user;
    *out = (ime_document_info){.revision = 1};
    return IME_OK;
}

static ime_result read_text(void *user, uint64_t revision, ime_range range, char *out)
{
    (void)user;
    (void)out;
    return revision == 1 && !range.start && !range.end ? IME_OK : IME_INVALID_ARGUMENT;
}

static ime_result reject(void *user, const ime_transaction *transaction, uint64_t *revision)
{
    (void)user;
    (void)transaction;
    (void)revision;
    return IME_REJECTED;
}

int main(void)
{
    CHECK(libcocoa_application_initialize());
    wh_context *host;
    wh_window *window;
    wh_input *input;
    const wh_window_options options = {.title = "Window and IME", .width = 200, .height = 120};
    const wh_input_callbacks callbacks = {0};
    CHECK(wh_context_create(&host) == WH_OK);
    CHECK(wh_window_create(host, &options, &window) == WH_OK);
    CHECK(wh_input_create(window, &callbacks, NULL, &input) == WH_OK);

    ime_runtime *runtime;
    ime_surface *surface;
    ime_context *context;
    ime_macos_input_ref responder = NULL;
    const ime_client client = {
        .struct_size = sizeof(ime_client), .get_document_info = document,
        .get_text = read_text, .apply_transaction = reject, .input_purpose = IME_INPUT_TEXT
    };
    CHECK(ime_runtime_create(NULL, &runtime) == IME_OK);
    CHECK(ime_macos_attach(runtime, wh_macos_content_view(window), &surface) == IME_OK);
    CHECK(ime_context_create(surface, &client, &context) == IME_OK);
    CHECK(ime_macos_bind(context, wh_macos_input_view(input), &responder) == IME_OK);
    CHECK(responder != NULL);
    wh_macos_input_set_text_client(input, responder);
    CHECK(ime_context_focus(context) == IME_OK);
    CHECK(ime_context_blur(context) == IME_OK);
    wh_macos_input_set_text_client(input, NULL);
    CHECK(ime_context_destroy(context) == IME_OK);
    CHECK(ime_surface_destroy(surface) == IME_OK);
    CHECK(ime_runtime_destroy(runtime) == IME_OK);
    wh_input_destroy(input);
    CHECK(wh_window_destroy(window) == WH_OK);
    CHECK(wh_context_destroy(host) == WH_OK);
    return 0;
}
