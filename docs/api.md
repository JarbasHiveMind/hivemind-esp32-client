# API
<!-- agent-hint
covers: functions, callbacks, states, binary types and message types of the public header
source: components/hivemind/include/hivemind.h, components/hivemind/include/hivemind_binary.h, components/hivemind/include/hivemind_protocol.h, components/hivemind/src/hivemind.c
generated: no
verify: for f in $(grep -oE '\bhm_(client|send)_[a-z_]+\(' components/hivemind/include/hivemind.h | sort -u | tr -d '('); do grep -q "$f" docs/api.md || exit 1; done && for s in $(sed -n '/HM_STATE_DISCONNECTED/,/}/p' components/hivemind/include/hivemind_protocol.h | grep -oE 'HM_STATE_[A-Z_]+' | sort -u); do grep -q "$s" docs/api.md || exit 1; done
see: examples.md
-->

Include `hivemind.h`. Every function that can fail returns an `esp_err_t`.

## Functions

| Function | Result |
| :--- | :--- |
| `hm_client_init(&client, &config)` | Makes a client. A wrong key format gives `ESP_ERR_INVALID_ARG`. A missing `host` or `password` gives `ESP_ERR_NO_MEM` |
| `hm_client_set_bus_cb(client, cb)` | Sets the callback for messages |
| `hm_client_set_binary_cb(client, cb)` | Sets the callback for binary data |
| `hm_client_set_state_cb(client, cb)` | Sets the callback for the state |
| `hm_client_connect(client)` | Starts the connection and returns at once |
| `hm_client_get_state(client)` | Gives the state |
| `hm_send_bus_message(client, type, data, context)` | Sends a bus message. You keep `data` and `context`, and delete them |
| `hm_send_utterance(client, text)` | Sends `recognizer_loop:utterance` with the language `en-us` |
| `hm_send_binary(client, bin_type, bytes, length)` | Sends binary data |
| `hm_client_disconnect(client)` | Closes the connection |
| `hm_client_free(client)` | Closes the connection and frees the memory |

The send functions return `ESP_ERR_INVALID_STATE` before the connection is ready. `ESP_OK` means
that the data went out, not that the server accepted it. For another language, use
`hm_send_bus_message` and set `lang` in the data.

A send of a bus message needs more than 8 KB of stack in the task that calls it. The component does
not set the stack size of the WebSocket task, so do not send a bus message from a callback. The
send functions have no lock. Call them from one task only.

## Callbacks

```c
void on_message(hm_client_t *client, const char *type, cJSON *data, cJSON *context);
void on_binary(hm_client_t *client, hm_bin_type_t bin_type, const uint8_t *data, size_t length);
void on_state(hm_client_t *client, hm_state_t state);
```

The message callbacks run in the WebSocket task. Copy what you need, because the data is not valid
after the callback returns.

For a bus message, `type` is its name. A spoken reply has the name `ovos.utterance.speak` or the
legacy name `speak`, so compare `type` with both. Other protocol messages reach the same
callback with an uppercase type, such as `PROPAGATE` or `PING`, and the payload as `data`. The
component answers none of them. It drops an `intercom` message.

The binary callback does not run with hivemind-core. hivemind-core puts metadata in each binary
message, and the decoder of the component cannot read such a message. The log shows
`failed to read metadata`.

`HM_STATE_READY` arrives two times for one connection. The first call comes before the device
sends the last handshake messages
([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)).

## States

| Value | State | Meaning |
| :--- | :--- | :--- |
| 0 | `HM_STATE_DISCONNECTED` | No connection |
| 1 | `HM_STATE_CONNECTING` | Waits for the server |
| 2 | `HM_STATE_HELLO_RECEIVED` | Has the first message of the server |
| 3 | `HM_STATE_HANDSHAKE_SENT` | Legacy handshake started |
| 4 | `HM_STATE_KEY_DERIVED` | Legacy key made |
| 5 | `HM_STATE_NOISE_HANDSHAKE_SENT` | Noise handshake started |
| 6 | `HM_STATE_READY` | The device has its session keys. The last handshake messages can still be on their way: see [Callbacks](#callbacks) |

## Binary types

| Type | Meaning on the server |
| :--- | :--- |
| `HM_BIN_RAW_AUDIO` | One block of a continuous microphone stream. The server listens for its wake word |
| `HM_BIN_STT_TRANSCRIBE` | A complete recording. The server sends the text back |
| `HM_BIN_STT_HANDLE` | A complete recording. The assistant answers it |
| `HM_BIN_TTS_AUDIO` | Speech audio from the server. The component cannot read it |
| `HM_BIN_NUMPY_IMAGE`, `HM_BIN_FILE`, `HM_BIN_UNDEFINED` | Other data |

The audio types need a server with
[hivemind-audio-binary-protocol](https://github.com/JarbasHiveMind/hivemind-audio-binary-protocol).
The component sends no metadata. The server takes the audio as 16 kHz, 16-bit mono, and uses its
default language.

---
[← Configuration](configuration.md) · [Home](index.md) · [Examples →](examples.md)
