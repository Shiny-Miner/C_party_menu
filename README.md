# INFO
This is a C written custom party menu code made by me. Please Credit only me: *Shiny Miner* if used.
It is inspired by an RPG Maker XP game I played which I forgot...
- Uses alpha blending and affine animations!!!



https://github.com/user-attachments/assets/654782f4-9f9c-49bf-850f-8d373893fc3c



## Build Instructions

Build the same as the CFRU:  `python scripts/make.py`

### Adding your ROM

Copy your ROM to this directory and rename it `BPRE0.gba`.

#### Configuration

The build system is smart enough to find enough free space on its own, and if you want it to be inserted at a particular address, you can specify it by updating the definition of `OFFSET_TO_PUT`:

```python
OFFSET_TO_PUT = 0x1C88650
SEARCH_FREE_SPACE = True   # Set to True if you want the script to search for free space
                           # Set to False if you don't want to search for free space as you for example update the engine
```

The build system will use `OFFSET_TO_PUT` to determine where in the ROM it should start looking for free space if `SEARCH_FREE_SPACE` is `True`.  Otherwise, the build system places the code to insert directly at `OFFSET_TO_PUT`.

#### Building the project itself

Once you're ready, run:

```shell
$ python scripts/make.py
```

This won't actually modify `BPRE0.gba`, instead your output will be in `test.gba`. Naturally, test it in an emulator before continuing.

### Thanks for template

Blurose for this template, he took out from CFRU
Skeli made the [build system used in the CFRU](https://github.com/Skeli789/Complete-Fire-Red-Upgrade) which is used here.
