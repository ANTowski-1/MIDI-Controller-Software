# MIDI controller software

### Copyright 2026, Antoni Kołaczek

## About project:
This repository contains software for my ESP32-S3 based MIDI controller.
Main repository: github.com/ANTowski-1/MIDI-controller

## Flashing instruction:
When flashing pre-build packages, use esptool (a python package) via CMD:
1. Verify you have python installed with `python --version`;
2. Install esptool with `pip install esptool` (use pipx if prompted, you can also install esptool from other sources);
3. Navigate to the download folder (i.e. `cd Downloads`);
4. Enter MIDI-Controller into flash mode, by pressing BOOT button (lower one), and then briefly clicking the RST button (the top button), and realizing the BOOT afterwards. Both buttons are located near IO header in TOP-Left of the board;
5. Run `esptool --baud 921600 --port <ESP Serial Port> --chip esp32s3 --before default_reset --after hard_reset write_flash -z --flash_mode dio --flash_freq 40m --flash_size detect 0x0000 <your.bin file>`;
6. Verify that flash completed by going into "about" tab in settings of the controller (press the left encoder), and check installed version (should show the tag of used release);
7. You are all set!
