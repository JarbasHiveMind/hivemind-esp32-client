# Getting started
<!-- agent-hint
covers: server setup, access key, the PSK and the static key, build options, a small program, audio
source: components/hivemind/include/hivemind.h, components/hivemind/src/hivemind.c; hivemind-core derive-psk
generated: no
verify: for f in hm_client_init hm_client_set_bus_cb hm_client_set_state_cb hm_client_connect hm_send_binary noise_psk_hex noise_static_key_hex; do grep -q "$f" docs/getting-started.md && grep -q "$f" components/hivemind/include/hivemind.h || exit 1; done
see: configuration.md
-->

This page shows how to set up the server, make the keys and write a program that connects.

You need ESP-IDF 5.1 or later, an ESP32 with Wi-Fi, `jq` and a computer for
[hivemind-core](https://github.com/JarbasHiveMind/HiveMind-core).

## 1. Set up the server

Install hivemind-core with prereleases allowed. The stable release fails at import with
`bitstring` 5 or later.

```bash
uv pip install --prerelease=allow hivemind-core
```

Start the server one time before you continue. The first start makes the public key of the server.

```bash
hivemind-core listen
```

The server also needs an agent behind it, such as OpenVoiceOS. With no agent, a question gets
silence. The
[HiveMind quick start](https://jarbashivemind.github.io/HiveMind-community-docs/quickstart/) shows
the setup.

## 2. Make an access key

Do this on the server:

```bash
hivemind-core add-client --name esp32 --allow recognizer_loop:utterance
```

The command prints an access key and a password. Without `--allow`, the server refuses each bus
message and all binary data of the device.

## 3. Make the device keys

The server and the device prove to each other that they know the same pre-shared key (PSK).
argon2id makes this key from the password. The component does not run argon2id, so you make the
key on the server and write it to the device. Run the command as the user that runs
hivemind-core:

```bash
hivemind-core derive-psk --password "the password from step 2" \
  --node-id "$(jq -r .public_key ~/.config/hivemind/hivemind-core/_identity.json)"
```

The command prints the PSK as 64 hexadecimal characters. The node ID is the public key of the
server, not the number that `add-client` prints. When the server has only the shared identity
file, use `~/.config/hivemind/_identity.json`. The PSK is valid for this server and this password
only.

The device also needs its own key, which stays the same after a restart:

```bash
python3 -c "import secrets; print(secrets.token_hex(32))"
```

hivemind-core remembers the first key of each client and refuses another one. Keep both keys
secret, as you do with the password.

## 4. Set the build options

ESP-IDF does not enable ChaCha20-Poly1305 by default. Add these lines to `sdkconfig.defaults` of
your project:

```text
CONFIG_MBEDTLS_HARDWARE_AES=y
CONFIG_MBEDTLS_PKCS5_C=y
CONFIG_MBEDTLS_CHACHA20_C=y
CONFIG_MBEDTLS_POLY1305_C=y
CONFIG_MBEDTLS_CHACHAPOLY_C=y
CONFIG_MBEDTLS_GCM_C=y
```

## 5. Write the program

Copy `components/hivemind` into the `components` directory of your project. Start Wi-Fi first, for
example with `example_connect()` from ESP-IDF, as the examples do.

```c
#include <string.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hivemind.h"

static const char *TAG = "app";

static void on_message(hm_client_t *client, const char *type, cJSON *data, cJSON *context)
{
    if (strcmp(type, "speak") == 0 || strcmp(type, "ovos.utterance.speak") == 0) {
        cJSON *text = cJSON_GetObjectItem(data, "utterance");
        if (cJSON_IsString(text)) {
            ESP_LOGI(TAG, "Answer: %s", text->valuestring);
        }
    }
}

static void on_state(hm_client_t *client, hm_state_t state)
{
    ESP_LOGI(TAG, "State: %d", state);
}

void start_hivemind(void)
{
    hm_config_t config = {
        .host = "server-address",
        .port = 5678,
        .username = "esp32",
        .access_key = "ACCESS_KEY",
        .password = "PASSWORD",
        .site_id = "kitchen",
        .reconnect_ms = 5000,
        .noise_psk_hex = "THE_PSK_FROM_STEP_3",
        .noise_static_key_hex = "THE_DEVICE_KEY_FROM_STEP_3",
    };
    hm_client_t *client = NULL;
    ESP_ERROR_CHECK(hm_client_init(&client, &config));
    hm_client_set_bus_cb(client, on_message);
    hm_client_set_state_cb(client, on_state);
    ESP_ERROR_CHECK(hm_client_connect(client));
}
```

When the handshake completes, the log shows state 6, `HM_STATE_READY`, two times. The connection is
ready at the second one. The server log shows `protocol v3 Noise session established`.

The handshake runs in the WebSocket task. Its functions hold about 5 KB of buffers, and that task has
a stack of 4 KB, because the component does not set another size
([issue 26](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/26)). Before you
build, set `.task_stack` in `ws_cfg` in `components/hivemind/src/hivemind.c` to a value well above
5 KB. No value was measured on a device.

## 6. Send audio

The server needs the
[hivemind-audio-binary-protocol](https://github.com/JarbasHiveMind/hivemind-audio-binary-protocol)
plugin. Without it, hivemind-core ignores audio. Install it on the server, then enable it as the
[audio protocol page](https://jarbashivemind.github.io/HiveMind-community-docs/server/audio-binary-protocol/)
shows:

```bash
uv pip install --prerelease=allow hivemind-audio-binary-protocol
```

Send from a task, not from the state callback. The first call with `HM_STATE_READY` comes before
the handshake ends, and a message at that moment breaks the connection
([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)). The task below
waits 500 ms after each new connection. Put it above `start_hivemind`:

```c
static void audio_task(void *arg)
{
    hm_client_t *client = arg;
    static uint8_t block[1024];
    bool ready = false;
    while (true) {
        /* Read 16 kHz, 16-bit mono samples into block. The read must wait for the samples. */
        if (hm_client_get_state(client) != HM_STATE_READY) {
            ready = false;
            continue;
        }
        if (!ready) {
            vTaskDelay(pdMS_TO_TICKS(500));
            ready = true;
        }
        hm_send_binary(client, HM_BIN_RAW_AUDIO, block, sizeof(block));
    }
}
```

Start the task at the end of `start_hivemind`:

```c
xTaskCreate(audio_task, "audio", 4096, client, 5, NULL);
```

The server listens for its wake word in this stream. The answer arrives as a bus message with
text. The device gets no speech audio.

`hm_send_utterance(client, "what time is it")` sends text. hivemind-core drops it
([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)).

---
[Home](index.md) · [Configuration →](configuration.md)
