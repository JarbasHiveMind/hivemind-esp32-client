/**
 * @file bus_names.h
 * @brief Reads bus messages that have a specification name and a legacy name.
 *
 * Most servers send such a message once, under one of its two names. Beside a
 * current OVOS, hivemind-core 4.0.0 sends it under the specification name, and
 * then again as a marked copy under the legacy name. Some skills send only the
 * legacy name, so that name alone does not show a copy.
 */
#pragma once

#include <stdint.h>
#include "cJSON.h"

/** Messages that can wait for their copies at the same time. */
#define BUS_COPIES_MAX 4

/** Messages with a specification name whose copy did not arrive. Zero means empty. */
typedef struct {
    uint32_t pending[BUS_COPIES_MAX];
    unsigned next;
} bus_copies_t;

/**
 * @brief Text of a spoken reply.
 * @return data.utterance, or NULL for another message or a copy.
 */
const char *bus_reply_text(bus_copies_t *copies, const char *type,
                           const cJSON *data, const cJSON *context);

/**
 * @brief Base64 WAV of the answer to speak:b64_audio.
 * @return data.audio, or NULL for another message or a copy.
 */
const char *bus_reply_audio(bus_copies_t *copies, const char *type,
                            const cJSON *data, const cJSON *context);
