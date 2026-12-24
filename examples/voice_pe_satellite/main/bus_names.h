/**
 * @file bus_names.h
 * @brief Name checks for bus messages that have a legacy and a spec name.
 *
 * A server sends each message once, under one of the two names.
 */
#pragma once

#include <stdbool.h>
#include <string.h>

/** True for a spoken reply (data.utterance). */
static inline bool bus_is_speak(const char *type)
{
    return strcmp(type, "ovos.utterance.speak") == 0 ||
           strcmp(type, "speak") == 0;
}

/** True for the audio answer to speak:b64_audio (data.audio, base64 WAV). */
static inline bool bus_is_speech_audio(const char *type)
{
    return strcmp(type, "ovos.audio.speech") == 0 ||
           strcmp(type, "speak:b64_audio.response") == 0;
}
