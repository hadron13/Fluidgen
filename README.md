## Minecraft Fluidgen
> Automates the tedious task of making colored fluid textures for Minecraft mods

## How to use
### 1. Compile
This requires any *C compiler*, compile this with `gcc fluidgen.c -o fluidgen.exe` on Windows, or `gcc fluidgen.c -o fluidgen -lm` on Linux

### 2. Configure
You must create a config file in order ot use fluidgen, it is a plain text file with lines that follows this structure:

> `input output color`

Where the input and output are the directory and name of the fluids. `_still.png` and `_flow.png` textures will be automatically appended to the paths. 

Color must be expressed as hexadecimal in `RGBA` format.

Example config file:

```
base_textures/water out/slop 826026ff
base_textures/water almond_water 1122AA80 
```

That configuration will generate the files: 

`slop_still.png` `slop_flow.png` (inside `out` directory)

`almond_water_still.png` `almond_water_flow.png` 

by tinting the base textures
`water_still.png` and `water_flow.png` (from inside `base_textures` directory)

### 3. Execute
Execute the program with

`fluidgen [config file] [modid]` in Windows or `./fluidgen [config file] [modid]` in Linux
E.g. `./fluidgen example.txt mymod`

`modid` is optional. Put if you want to generate the atlas file, required for fluid textures to load in many versions.
