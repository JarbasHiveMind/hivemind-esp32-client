# Getting started
<!-- agent-hint
covers: access key on the server, the PSK and the static key, a small program, the first connection
source: components/hivemind/include/hivemind.h, components/hivemind/src/hivemind.c; hivemind-core derive-psk
generated: no
verify: for f in hm_client_init hm_client_set_bus_cb hm_client_set_state_cb hm_client_connect hm_send_binary noise_psk_hex noise_static_key_hex; do grep -q "$f" docs/getting-started.md && grep -q "$f" components/hivemind/include/hivemind.h || exit 1; done
see: configuration.md
-->

At the end of this page a device has an encrypted connection to your server.

You need ESP-IDF 5.1 or later, an ESP32 with Wi-Fi, and a computer that runs
[hivemind-core](https://github.com/JarbasHiveMind/HiveMind-core).

## 1. Make an access key

Do this on the server:

```bash
hivemind-core add-client --name esp32 --allow recognizer_loop:utterance
```

The command prints an access key and a password. Without `--allow`, the server refuses every bus
message of the device.

## 2. Make the device keys

The server and the device prove to each other that they know the password. On other clients,
argon2id makes a key from the password. This component does not do that on the chip, so you make
the key on the server and write it to the device.

```bash
hivemind-core derive-psk --password "the password from step 1" \
  --node-id "$(jq -r .public_key ~/.config/hivemind/hivemind-core/_identity.json)"
```

The last line is the pre-shared key (PSK): 64 hexadecimal characters. The node ID is the public key
of the server, not the number that `add-client` prints. The PSK is valid for this server and this
password only.

The device also needs its own key, which stays the same after a restart:

```bash
python3 -c "import secrets; print(secrets.token_hex(32))"
```

hivemind-core remembers the first key of each client and refuses another one. Keep both keys
secret, as you do with the password.

## 3. Write the program

Start Wi-Fi first, for example with `example_connect()` from ESP-IDF, as the examples do.

```c
#include <string.h>
#include "esp_log.h"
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
        .noise_psk_hex = "THE_PSK_FROM_STEP_2",
        .noise_static_key_hex = "THE_DEVICE_KEY_FROM_STEP_2",
    };
    hm_client_t *client = NULL;
    ESP_ERROR_CHECK(hm_client_init(&client, &config));
    hm_client_set_bus_cb(client, on_message);
    hm_client_set_state_cb(client, on_state);
    ESP_ERROR_CHECK(hm_client_connect(client));
}
```

The connection is ready when the log shows state 6, `HM_STATE_READY`. The server log shows
`protocol v3 Noise session established`.

## 4. Send something

Send from a task, not from the state callback. The first call with `HM_STATE_READY` comes before
the handshake ends, and a message at that moment breaks the connection
([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)).

```c
static void audio_task(void *arg)
{
    hm_client_t *client = arg;
    static uint8_t block[1024];
    while (hm_client_get_state(client) != HM_STATE_READY) {
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    vTaskDelay(pdMS_TO_TICKS(500));
    while (true) {
        /* fill block with 16 kHz, 16-bit mono samples */
        hm_send_binary(client, HM_BIN_RAW_AUDIO, block, sizeof(block));
    }
}
```

Plain hivemind-core ignores audio. The server needs the
[hivemind-audio-binary-protocol](https://github.com/JarbasHiveMind/hivemind-audio-binary-protocol)
plugin.

`hm_send_utterance(client, "what time is it")` sends text. hivemind-core drops it because of
[issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18).

---
[Home](index.md) · [Configuration →](configuration.md)
