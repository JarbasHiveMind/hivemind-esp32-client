# HiveMind client for ESP32
<!-- agent-hint
covers: what the component does, its state, and where each topic is documented
source: components/hivemind/include/hivemind.h, components/hivemind/idf_component.yml
generated: no
verify: for f in getting-started configuration api examples voice-pe troubleshooting integration-testing; do grep -q "docs/$f.md" README.md && test -f "docs/$f.md" || exit 1; done
see: docs/index.md
-->

This ESP-IDF component connects an ESP32 to
[hivemind-core](https://github.com/JarbasHiveMind/HiveMind-core). hivemind-core gives the device
access to an agent, such as an [OpenVoiceOS](https://openvoiceos.org) assistant. The connection is
encrypted. A key that you write to the device proves its identity to the server.

> **Experimental.** No test in this repository runs on a device or connects to hivemind-core.
> No example can connect to hivemind-core 5 without a change, because the examples have no setting
> for the device keys ([Examples](docs/examples.md#add-the-keys)).
> The source shows large limits with hivemind-core 5. The server drops each bus message that
> the device sends, such as an utterance
> ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)). The device
> cannot read a binary message from the server, so no speech audio arrives. The handshake holds
> about 5 KB of buffers in the WebSocket task, which has a stack of 4 KB, so it can overflow the
> stack.

## Add it to a project

You need ESP-IDF 5.1 or later. Copy the component into the `components` directory of your project:

```bash
git clone https://github.com/JarbasHiveMind/hivemind-esp32-client
mkdir -p your-project/components
cp -r hivemind-esp32-client/components/hivemind your-project/components/
```

[Getting started](docs/getting-started.md) shows the server setup, the build options, the device
keys and a small program.

## Documentation

| Page | Content |
| :--- | :--- |
| [Documentation index](docs/index.md) | The page list and the protocol support |
| [Getting started](docs/getting-started.md) | Make the access key and the device keys, connect |
| [Configuration](docs/configuration.md) | Each field of `hm_config_t` and the build options |
| [API](docs/api.md) | Functions, callbacks, states and binary types |
| [Examples](docs/examples.md) | The text example and the microphone example |
| [Voice PE](docs/voice-pe.md) | The example for the Home Assistant Voice Preview Edition |
| [Troubleshooting](docs/troubleshooting.md) | Log messages, causes and known defects |
| [Testing](docs/integration-testing.md) | Tests on a computer and the firmware build |
| [Microcontrollers in the HiveMind docs](https://jarbashivemind.github.io/HiveMind-community-docs/satellites/microcontrollers/) | This component and the MicroPython client in the HiveMind mesh |

## Related projects

- [hivemind-micropython-client](https://github.com/JarbasHiveMind/hivemind-micropython-client): a
  client for MicroPython.
- [hivemind-websocket-client](https://github.com/JarbasHiveMind/hivemind-websocket-client): the
  Python client.

## License

Apache 2.0. See [LICENSE](LICENSE).
