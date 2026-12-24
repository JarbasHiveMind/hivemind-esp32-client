/**
 * @file test_bus_names.c
 * @brief Unit tests for the bus message name checks of the Voice PE example.
 */
#include "unity.h"

#include "bus_names.h"

TEST_CASE("speak matches the spec name and the legacy name", "[bus_names]")
{
    TEST_ASSERT_TRUE(bus_is_speak("ovos.utterance.speak"));
    TEST_ASSERT_TRUE(bus_is_speak("speak"));
}

TEST_CASE("speak rejects the related names", "[bus_names]")
{
    TEST_ASSERT_FALSE(bus_is_speak("ovos.utterance.speak.b64"));
    TEST_ASSERT_FALSE(bus_is_speak("speak:b64_audio"));
    TEST_ASSERT_FALSE(bus_is_speak("speak:b64_audio.response"));
    TEST_ASSERT_FALSE(bus_is_speak("ovos.audio.speech"));
}

TEST_CASE("speech audio matches the spec name and the legacy name", "[bus_names]")
{
    TEST_ASSERT_TRUE(bus_is_speech_audio("ovos.audio.speech"));
    TEST_ASSERT_TRUE(bus_is_speech_audio("speak:b64_audio.response"));
}

TEST_CASE("speech audio rejects the request names", "[bus_names]")
{
    TEST_ASSERT_FALSE(bus_is_speech_audio("speak:b64_audio"));
    TEST_ASSERT_FALSE(bus_is_speech_audio("ovos.utterance.speak.b64"));
    TEST_ASSERT_FALSE(bus_is_speech_audio("ovos.utterance.speak"));
}
