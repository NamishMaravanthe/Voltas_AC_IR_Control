# Voltas AC Infrared Control Experiments

ESP32/Arduino experiments for transmitting and capturing infrared commands for a Voltas air conditioner.

## Included sketches

- `Rem_Voltas/` — uses the `IRVoltas` protocol helper and button input to issue AC commands.
- `RAWSEND/` — sends a manually specified raw timing sequence.
- `Raw_AC/` — transmits a captured raw IR timing array.
- `Get_RAW/` — receives and decodes IR signals, with transmit-related declarations also present.

## Hardware and dependencies

- ESP32 or compatible Arduino board
- IR LED and suitable transistor driver circuit
- IR receiver module for `Get_RAW`
- Button input for the remote-control sketch
- `IRremoteESP8266` library (headers used include `IRsend`, `IRrecv`, `IRutils` and `ir_Voltas`)

The sketches define GPIO 4 for IR transmission and GPIO 15 for the receiver/button in the relevant versions. Confirm each sketch's pin definitions before wiring.

## Workflow

1. Use `Get_RAW` with an IR receiver to capture a command from the original remote.
2. Inspect the decoded output and timing data.
3. Test the corresponding transmit sketch with an IR LED driver aimed at the AC unit.
4. Keep the raw timings specific to the remote and command you captured.

## Notes

- Raw IR timings are device- and command-specific; the included values may not represent every Voltas model.
- An ESP32 GPIO should not drive a high-current IR LED directly. Use a suitable transistor driver and current-limiting resistor.
- This is an experimental remote-control project, not an official Voltas product.
