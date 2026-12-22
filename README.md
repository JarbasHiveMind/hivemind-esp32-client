# HiveMind client for ESP32
<!-- agent-hint
covers: what the component does, its state, and where each topic is documented
source: components/hivemind/include/hivemind.h, components/hivemind/idf_component.yml
generated: no
verify: for f in getting-started configuration api examples voice-pe troubleshooting integration-testing; do grep -q "docs/$f.md" README.md && test -f "docs/$f.md" || exit 1; done
see: docs/index.md
-->

This ESP-IDF component connects an ESP32 to
[hivemind-core](https://github.com/JarbasHiveMind/HiveMind-core), the server that gives a device
access to an [OpenVoiceOS](https://openvoiceos.org) assistant. The connection is encrypted with
a key that you write to the device.

> **Experimental.** No one has reported a run on a real board. In a test on a computer, the
> connection and binary audio worked with hivemind-core 5. Bus messages, such as an utterance, did
> not arrive: see [issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18).

## Add it to a project

You need ESP-IDF 5.1 or later. Copy the component into the `components` directory of your project:

```bash
git clone https://github.com/JarbasHiveMind/hivemind-esp32-client
cp -r hivemind-esp32-client/components/hivemind your-project/components/
```

[Getting started](docs/getting-started.md) shows the key that the device needs and a small program.

## Documentation

| Page | Content |
| :--- | :--- |
| [Getting started](docs/getting-started.md) | Make the access key and the device keys, connect |
| [Configuration](docs/configuration.md) | Each field of `hm_config_t` and the build options |
| [API](docs/api.md) | Functions, callbacks, states and protocol support |
| [Examples](docs/examples.md) | The text example and the microphone example |
| [Voice PE](docs/voice-pe.md) | The example for the Home Assistant Voice Preview Edition |
| [Troubleshooting](docs/troubleshooting.md) | Log messages, causes and known defects |
| [Testing](docs/integration-testing.md) | Tests on a computer and the firmware build |

## Related projects

- [hivemind-micropython-client](https://github.com/JarbasHiveMind/hivemind-micropython-client): a
  client for MicroPython.
- [hivemind-websocket-client](https://github.com/JarbasHiveMind/hivemind-websocket-client): the
  Python client, which has the full protocol.

## License

Apache 2.0. See [LICENSE](LICENSE).
