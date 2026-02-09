# MD6mesh-anim-converter
An MD6mesh and MD6anim converter, This converts straight to MD5 the Doom 3 model format. I was asked by Motorsep to assist with creating a loader and exporter for MD6. 

## Build
You should be able to build this using any IDE that supports CMake/Build through CMake CLI. This was tested using Windows, I have no idea if it works on linux.
There is no external dependencies required except for GLM. Simply run the Setup.bat, and it will set up any dependencies required for you. I've also provided a precompiled binary in case you don't want to build the codebase.

## Usage
1. Put any md6 files you wish to convert next to the exectuable.
1. Run exectuable
1. Put in the full filename for example: turret.md6mesh
1. A generated MD5mesh/anim will be exported into the folder "base/exported" next to the exectuable.

## License
All code presented here is under the GPL 3.0 license. If you link/use the code found here in any way you are obligated to release your source upon release and include the license. You can find more information in the license file provided.

## Credits
- Motorsep: For initial idea and for providing an output that was partially correct.
- IceColdDuke: Some useful information in regard to the MD6mesh format that I found using wayback machine.
- Samson: For providing a MD5 importer/exporter in Blender.
