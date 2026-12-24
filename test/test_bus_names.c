/**
 * @file test_bus_names.c
 * @brief Unit tests for the replies that the Voice PE example reads from the bus.
 */
#include "unity.h"
#include <stdbool.h>
#include <string.h>

#include "bus_names.h"

typedef const char *(*reader_t)(bus_copies_t *, const char *,
                                const cJSON *, const cJSON *);

/* The two readers, with the names and the field that each one must accept. */
static const struct {
    reader_t read;
    const char *spec, *legacy, *field;
} READERS[] = {
    { bus_reply_text, "ovos.utterance.speak", "speak", "utterance" },
    { bus_reply_audio, "ovos.audio.speech", "speak:b64_audio.response", "audio" },
};
#define FOR_EACH_READER(r) for (int r = 0; r < 2; r++)

/* Give one frame to reader r. True when the example must play it. */
static bool plays(int r, bus_copies_t *copies, const char *type,
                  const char *content, bool marked)
{
    cJSON *data = cJSON_CreateObject();
    cJSON *context = cJSON_CreateObject();
    cJSON_AddStringToObject(data, READERS[r].field, content);
    if (marked) cJSON_AddTrueToObject(context, "_namespace_compat_twin");
    const char *got = READERS[r].read(copies, type, data, context);
    bool same = got && strcmp(got, content) == 0;
    cJSON_Delete(data);
    cJSON_Delete(context);
    return same;
}

TEST_CASE("a frame and its marked copy play once", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "UklGRg==", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "UklGRg==", true));
        /* The next equal pair is a new reply. */
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "UklGRg==", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "UklGRg==", true));
    }
}

TEST_CASE("two equal frames with the legacy name both play", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", false));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", false));
    }
}

TEST_CASE("one frame under either name plays", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t legacy = {0}, spec = {0};
        TEST_ASSERT_TRUE(plays(r, &legacy, READERS[r].legacy, "ok", false));
        TEST_ASSERT_TRUE(plays(r, &spec, READERS[r].spec, "ok", false));
    }
}

TEST_CASE("a legacy frame before the pair is a separate reply", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", false));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "ok", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "ok", true));
    }
}

TEST_CASE("an equal legacy frame without the mark plays", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "ok", false));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", false));
    }
}

TEST_CASE("one frame hides one marked frame with the same content", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", true));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "ok", false));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "other", true));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "ok", true));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].legacy, "ok", true));
    }
}

TEST_CASE("mixed pairs from two senders play once each", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "one", false));
        TEST_ASSERT_TRUE(plays(r, &c, READERS[r].spec, "two", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "one", true));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[r].legacy, "two", true));
    }
}

TEST_CASE("other names and missing content give nothing", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        TEST_ASSERT_FALSE(plays(r, &c, "speak:b64_audio", "ok", false));
        TEST_ASSERT_FALSE(plays(r, &c, "ovos.utterance.speak.b64", "ok", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[1 - r].spec, "ok", false));
        TEST_ASSERT_FALSE(plays(r, &c, READERS[1 - r].legacy, "ok", false));
        TEST_ASSERT_NULL(READERS[r].read(&c, READERS[r].spec, NULL, NULL));
    }
}

TEST_CASE("a message without a context plays", "[bus_names]")
{
    FOR_EACH_READER(r) {
        bus_copies_t c = {0};
        cJSON *data = cJSON_CreateObject();
        cJSON_AddStringToObject(data, READERS[r].field, "ok");
        TEST_ASSERT_EQUAL_STRING("ok", READERS[r].read(&c, READERS[r].spec, data, NULL));
        TEST_ASSERT_EQUAL_STRING("ok", READERS[r].read(&c, READERS[r].legacy, data, NULL));
        cJSON_Delete(data);
    }
}
