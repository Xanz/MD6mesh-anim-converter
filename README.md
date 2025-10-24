# MD6mesh-anim-converter
An MD6mesh and MD6anim converter, This converts straight to MD5. I was asked by Motorsep to assist with creating a 
loader and exporter for MD6. This hadn't been done in an open source fashion before. I decided to start from scratch rather than continue the work being done in Python(I hate the language.).
I wrote an MD6 parser and loader for my game engine and then simply wrote an MD5 exporter. This is taken directly from my engine albeit with the rendering code and animation transform code missing needed to natively play MD6.
You will have to wait for a full release of my engine to see that code. This is a direct import to export to MD5mesh and anim.

## Build
You should be able to build this using any IDE, I'm not going to provide exact instructions for using CMake, but you should be able to follow any guide for cmake builds. This was tested using Windows, I have no idea if it works on linux.
There is no external dependencies required except for GLM. Simply run the Setup.bat, and it will set up any dependencies required for you. I've also provided a precompiled binary in case you don't want to build the codebase.

## Usage
1. Put any md6 files you wish to convert next to the exectuable.
1. Run exectuable
1. Put in the full filename for example: turret.md6mesh
1. A generated MD5mesh/anim will be exported into the folder "base/exported" next to the exectuable.

## Why release publicly?
I could have kept this completely closed source, but I knew that other people would find the code useful and I hate paid gatekeeping of basic games development tools. I hope people are able to use this code to convert to other formats and that the MD6 format can become something that everyone can use rather than being limited to only Id Software developers and closed source tools.
I also think that overall providing information/tools like this to everyone ultimately allows for better learning and education about games development.

## How
I figured this might be of interest to other people wanting to understand the process of how you go about reversing a format that has no public documentation and very little information as to what isn't or is required. For example there is also md6skel files that are completely unknown and hasn't been released publicly.
I took a very simple approach to this match as many concepts to existing file formats, this gave most of the basic information required to reverse the format pretty quickly. The big thing though was to understand the differences between the two numbers for example a vert position in MD5 is very different to the numbers I was seeing in MD6.
The overall game plan for me to was to natively load the MD6 format first and render it in my engine. So that's what I was focused on, once you can load and render the format correctly exporting is a matter of comparing the values and trying different calculations to get the desired result. For all of these steps I did things in stages so always get the MD6mesh side working first rather than worrying about importing animations etc.

Some things to note is that while I was able to fully convert to MD5, there is still a ton of things that I simply cannot answer about the MD6 format and honestly I don't think will ever be answered unless Id Software actually release a loader/exporter for the format. Overall I am not an expert and I'm sure there is things that could be done better or possibly more secrets to uncover in the MD6 format in the future.

## License
All code presented here is under the GPL 3.0 license. If you link/use the code found here in any way you are obligated to release your source upon release and include the license. You can find more information in the license file provided.

## Credits
- Motorsep: For initial idea and for providing an output that was partially correct.
- IceColdDuke: Some useful information in regard to the MD6mesh format that I found using wayback machine.
- Samson: For providing a MD5 importer/exporter in Blender.
