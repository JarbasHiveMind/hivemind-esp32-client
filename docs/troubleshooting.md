# Troubleshooting
<!-- agent-hint
covers: log messages of the device and the server, their cause, known defects
source: components/hivemind/src/hivemind.c, components/hivemind/src/hivemind_protocol.c, components/hivemind/src/hivemind_noise.c
generated: no
verify: for t in 'cannot complete the Noise' 'Noise handshake authentication FAILED' 'Invalid noise_psk_hex' 'Cannot send: not in READY state' 'closing session' 'Envelope buffer too small'; do grep -q "$t" docs/troubleshooting.md && grep -rqF "$t" components/hivemind/src || exit 1; done
see: integration-testing.md
-->

Read the log of the device with `idf.py monitor`, and the log of hivemind-core at the same time.
The server names the reason for most refusals.

## Log of the device

| Text | Cause | What to do |
| :--- | :--- | :--- |
| `cannot complete the Noise handshake and legacy_hub is disabled` | The device has no PSK, or the server does not offer version 3 with ChaCha20-Poly1305 | Set `noise_psk_hex` |
| `Invalid noise_psk_hex (need 64 hex chars)` | The PSK has the wrong length or format | Copy the 64 characters that `derive-psk` prints |
| `Noise handshake authentication FAILED` | The PSK is wrong | Make it again with the password and the public key of this server |
| `Cannot send: not in READY state` or `Cannot send binary: not in READY state` | The connection is not ready | Wait for the [second state 6](api.md#callbacks) |
| `Noise transport decrypt failed` and `closing session` | A message larger than 8 KB arrived ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)) | Keep the answers short |
| `Envelope buffer too small` or `JSON output buffer too small` | A sent message is larger than the [limit](configuration.md#limits) | Send less data |
| `failed to read metadata` and `Binary decode failed` | The server sent a binary message, which the component cannot read | No setting helps |
| `unknown message type: shake` | Normal in each handshake | Nothing |

The component does not close the connection when a handshake fails on the device. The state stays
below 6 until the connection ends: at 2 when the device refuses the offer of the server, and at 5
when the Noise handshake fails. After each lost connection the component tries again, with no limit
and no check of the reason
([issue 22](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/22)).

A stack overflow can come from the handshake in the WebSocket task.
[Write the program](getting-started.md#5-write-the-program) shows how to give that task a larger
stack. It can also come from a bus message that a task with a small stack sends. See
[Limits](configuration.md#limits).

## Log of the server

| Text | Cause | What to do |
| :--- | :--- | :--- |
| `invalid api key` | Wrong access key | Check `access_key` |
| `bad authorization` | `username` or `access_key` is empty | Set both |
| `contradicts the pinned key` | The device has another static key than before | Set `noise_static_key_hex`, then run `hivemind-core reset-noise-pin` with the Node ID number of the client |
| `dropping malformed wire frame` | A bus message of this component ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)) | No setting helps |
| `rejecting malformed wire frame` | A message went out before the handshake ended ([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)) | Send from a task that waits after each new connection, as in [Send audio](getting-started.md#6-send-audio) |
| `Ignoring received binary` | The server has no audio plugin | Install hivemind-audio-binary-protocol |
| `policy denied binary payload` | The client has no grant at all. One grant of any message type also admits binary data | Run `hivemind-core allow-msg recognizer_loop:utterance <client id>` |

## Nothing arrives at the server

1. Check that the device has an address in the same network as the server.
2. Check the port from a computer: `nc -z server-address 5678`.
3. Check that hivemind-core listens on an address that the device can reach, not on `127.0.0.1`.

When the server gets the audio but no answer comes back, check that an agent runs behind
hivemind-core. With no agent, a question gets silence.

## Voice PE

| Text | Meaning |
| :--- | :--- |
| `XMOS codec NOT detected` | The microphone processor does not answer. It has its own firmware, which this example does not install |
| `AIC3204 NOT detected` | The speaker codec does not answer. The firmware then stops with an error |

---
[← Voice PE](voice-pe.md) · [Home](index.md) · [Testing →](integration-testing.md)
