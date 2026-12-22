# Troubleshooting
<!-- agent-hint
covers: log messages of the device and the server, their cause, known defects
source: components/hivemind/src/hivemind.c, components/hivemind/src/hivemind_protocol.c, components/hivemind/src/hivemind_noise.c
generated: no
verify: for t in 'Hub cannot complete the Noise' 'Noise handshake authentication FAILED' 'Invalid noise_psk_hex' 'Cannot send: not in READY state' 'closing session' 'Envelope buffer too small'; do grep -q "$t" docs/troubleshooting.md && grep -rqF "$t" components/hivemind/src || exit 1; done
see: integration-testing.md
-->

Read the log of the device with `idf.py monitor`, and the log of hivemind-core at the same time.
The server names the reason for most refusals.

## Log of the device

| Text | Cause | What to do |
| :--- | :--- | :--- |
| `Hub cannot complete the Noise handshake and legacy_hub is disabled` | The device has no PSK, or the server has no protocol version 3 | Set `noise_psk_hex` |
| `Invalid noise_psk_hex (need 64 hex chars)` | The PSK has the wrong length or format | Copy only the last line that `derive-psk` prints |
| `Noise handshake authentication FAILED` | The PSK is wrong | Make it again with the password and the public key of this server |
| `Cannot send: not in READY state` | The connection is not ready | Wait for state 6 |
| `Noise transport decrypt failed` and `closing session` | A message larger than 8 KB arrived ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)) | Keep the answers short |
| `Envelope buffer too small` | A sent message is larger than 8 KB | Send less data |
| `unknown message type: shake` | Normal in each handshake | Nothing |

After a failed handshake the state stays at 2 or 5, and the component does not try again. After a
refusal by the server it tries again without end
([issue 22](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/22)).

## Log of the server

| Text | Cause | What to do |
| :--- | :--- | :--- |
| `invalid api key` | Wrong access key | Check `access_key` |
| `contradicts the pinned key` | The device has another static key than before | Set `noise_static_key_hex`, then run `hivemind-core reset-noise-pin` with the Node ID number of the client |
| `dropping malformed wire frame` | A bus message of this component ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)) | No setting helps |
| `UnsupportedProtocolVersion` | A message went out before the handshake ended ([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)) | Send from a task |
| `Ignoring received binary audio input` | The server has no audio plugin | Install hivemind-audio-binary-protocol |

## Nothing arrives at the server

1. Check that the device has an address in the same network as the server.
2. Check the port from a computer: `nc -z server-address 5678`.
3. Check that hivemind-core listens on an address that the device can reach, not on `127.0.0.1`.

## Voice PE

| Text | Meaning |
| :--- | :--- |
| `XMOS codec NOT detected` | The microphone processor does not answer. It has its own firmware, which this example does not install |
| `AIC3204 NOT detected` | The speaker codec does not answer |

---
[← Voice PE](voice-pe.md) · [Home](index.md) · [Testing →](integration-testing.md)
