# nRF5340 Radio Test with RTT Shell

RTT-based shell interface for the `radio_test` sample on nRF5340. Control TX carrier, power levels, and FEM settings via Segger RTT instead of UART.

**SDK Version:** nRF Connect SDK v3.2.1

## Building

### Prerequisites

Source the nRF Connect SDK environment:
```bash
source /opt/ncs/sdks/ncs-v3.2.1/activate-nrf.sh
```

### For nRF5340-DK (with nRF21540-EK shield)
```bash
west build -b nrf5340dk/nrf5340/cpunet . --sysbuild -- -DSHIELD=nrf21540ek -Dremote_shell_FILE_SUFFIX=rtt
west flash --snr <SERIAL>
```

### For nRF5340-DK (without FEM)
```bash
west build -b nrf5340dk/nrf5340/cpunet . --sysbuild -- -Dremote_shell_FILE_SUFFIX=rtt
west flash --snr <SERIAL>
```

### For custom nrf5340_fem board
```bash
west build -b nrf5340_fem/nrf5340/cpunet . --sysbuild -- -Dremote_shell_FILE_SUFFIX=rtt -DBOARD_ROOT=.
west flash --snr <SERIAL>
```

## Pre-built Hex Files

Located in `hex_files/`:
- `nrf5340dk_radio_test_rtt.hex` - Merged hex for nRF5340-DK with nRF21540-EK
- `nrf5340_fem_radio_test_rtt.hex` - Merged hex for custom FEM board
- `nrf5340_fem_appcore.hex` - App core only (custom board)
- `nrf5340_fem_netcore.hex` - Network core only (custom board)

### Programming with nrfjprog (merged hex)
```bash
nrfjprog --program hex_files/nrf5340dk_radio_test_rtt.hex --chiperase --verify --reset --snr <SERIAL>
```

### Programming with nrfutil (separate cores)
```bash
nrfutil device program --firmware hex_files/nrf5340_fem_appcore.hex --serial-number <SERIAL> --options chip_erase_mode=ERASE_ALL
nrfutil device program --firmware hex_files/nrf5340_fem_netcore.hex --serial-number <SERIAL> --core network --options reset=RESET_SYSTEM
```

## Connecting via RTT

```bash
west rtt -d build/remote_shell --dev-id <SERIAL>
```

Or use JLinkRTTViewer with device `nRF5340_XXAA_APP`.

## Shell Commands

```
start_channel <0-80>       # Set frequency (2400 + channel MHz), e.g., 40 = 2440 MHz
output_power <level>       # pos10dBm, pos0dBm, neg4dBm, etc.
fem tx_power_control <val> # FEM gain (0-31)
start_tx_carrier           # Start constant carrier
cancel                     # Stop carrier
parameters_print           # Show current settings
help                       # List all commands
```

## Custom Board: nrf5340_fem

Custom board configuration for nRF5340 with nRF21540 FEM:
- VREGH disabled (LDO mode only)
- HFXO/LFXO with external load capacitors
- FEM pins: PDN=P0.20, RXEN=P0.21, MODE=P0.22, TXEN=P0.23, ANT-SEL=P0.29
- SPI: CLK=P0.08, MOSI=P0.09, MISO=P0.10, CS=P0.11

## Directory Structure

```
.
├── CMakeLists.txt          # Main app CMake
├── Kconfig                 # App Kconfig
├── prj.conf                # Default project config
├── sysbuild.cmake          # Sysbuild config (uses local remote_shell)
├── sysbuild.conf           # Sysbuild Kconfig
├── src/                    # radio_test source
├── boards/                 # Board overlays
│   └── custom/nrf5340_fem/ # Custom FEM board definition
├── sysbuild/
│   └── remote_shell/       # RTT shell bridge (app core)
│       ├── src/main_rtt.c  # RTT implementation
│       └── boards/         # Board-specific RTT configs
└── hex_files/              # Pre-built firmware
```
