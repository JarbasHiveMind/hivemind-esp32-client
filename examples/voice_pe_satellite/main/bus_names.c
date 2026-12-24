/**
 * @file bus_names.c
 * @brief Reads bus messages that have a specification name and a legacy name.
 */
#include "bus_names.h"

#include <stdbool.h>
#include <string.h>

/* ovos-bus-client sets this key in the context of the copy. A skill that
 * answers a copy can pass the key on, so the key alone does not show a copy. */
#define COPY_KEY "_namespace_compat_twin"

/* FNV-1a. Never 0, because 0 is an empty place in bus_copies_t. */
static uint32_t content_hash(const char *spec_name, const char *content)
{
    uint32_t h = 2166136261u;
    for (const char *p = spec_name; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    for (const char *p = content; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    return h ? h : 1;
}

static bool take_pending(bus_copies_t *copies, uint32_t hash)
{
    for (unsigned i = 0; i < BUS_COPIES_MAX; i++) {
        if (copies->pending[i] == hash) {
            copies->pending[i] = 0;
            return true;
        }
    }
    return false;
}

static const char *read_once(bus_copies_t *copies, const char *type,
                             const char *spec_name, const char *legacy_name,
                             const char *field, const cJSON *data,
                             const cJSON *context)
{
    bool is_spec = strcmp(type, spec_name) == 0;
    if (!is_spec && strcmp(type, legacy_name) != 0) return NULL;

    const char *content = cJSON_GetStringValue(
        cJSON_GetObjectItemCaseSensitive(data, field));
    if (!content) return NULL;

    if (is_spec) {
        copies->pending[copies->next] = content_hash(spec_name, content);
        copies->next = (copies->next + 1) % BUS_COPIES_MAX;
    } else if (cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(context, COPY_KEY)) &&
               take_pending(copies, content_hash(spec_name, content))) {
        return NULL;
    }
    return content;
}

const char *bus_reply_text(bus_copies_t *copies, const char *type,
                           const cJSON *data, const cJSON *context)
{
    return read_once(copies, type, "ovos.utterance.speak", "speak",
                     "utterance", data, context);
}

const char *bus_reply_audio(bus_copies_t *copies, const char *type,
                            const cJSON *data, const cJSON *context)
{
    return read_once(copies, type, "ovos.audio.speech",
                     "speak:b64_audio.response", "audio", data, context);
}
