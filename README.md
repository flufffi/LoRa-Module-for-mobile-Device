# LoRa Messenger – Phone Node

A small handheld for sending text messages over LoRa, no display, no buttons, no battery. It plugs into a phone over USB-C, gets its power from there, and everything is done in the eshtastic app.

Status: work in progress, the microcontroller isn't decided yet.

## What it does

It runs Meshtastic, so the phone gets everything the app offers: normal keyboard, message history, channels, direct messages, node list. The app connects over Bluetooth, and on Android it also works directly over the USB cable as a serial connection.

As long as it has power it also works as a normal mesh node and relays messages from other devices. It doesn't have to be plugged into a phone for that, a power bank or USB charger works too, for example as a fixed node near a window.


## Power

No battery, so it only runs when something is plugged in. The phone needs to support powering USB devices (USB OTG), which most phones do these days.

It does take some battery from the phone. With an nRF52840 the draw should stay pretty low. I'll measure it once it's built.

## Firmware

The firmware is MeshCore, based on the existing ProMicro variant (`ProMicro_companion_radio_ble`). MeshCore itself isn't my work, it comes from the [MeshCore project](https://github.com/meshcore-dev/MeshCore) (MIT). My adaptations for this board were written with AI assistance (Claude).

The pin mapping is the same as in the stock variant, so the official build should run on this board too. Flashing works by dropping a UF2 file on the USB drive that appears after a double reset (RST to GND twice).
I used Claude (AI) for the software side: comparing my pin mapping with the MeshCore variant, picking the right build and working out the settings.

Settings so it can talk to the other nodes:

- Preset `EU/UK (Narrow)`: 869.618 MHz, SF8, 62.5 kHz, CR 4/8 (same on all devices)
- same channel name and key for private channels
- Bluetooth PIN is 123456 by default because there's no display, so I change it

## Notes

- Messages max out at around 200 characters. Umlauts and other special characters count as 2 bytes.
- Range in town is roughly 1–3 km at street level, more if the antenna is higher up.
- In the EU, Meshtastic uses 869.525 MHz, where up to 500 mW at 10 % duty cycle is allowed (most of the band is 25 mW / 1 %).
- Don't transmit without an antenna attached, it can kill the PA on the SX1262.
- Make sure the antenna is actually for 868 MHz and not 433 MHz.

## Repo layout (planned)

```
hardware/    schematic, layout, gerbers, BOM
enclosure/   3D printed case (STEP/STL)
firmware/    Meshtastic variant
docs/        photos, measurements
```

## License

Not decided yet. Probably MIT for firmware and CERN-OHL for hardware.
