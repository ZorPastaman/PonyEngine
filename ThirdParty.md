# Third-Party Software

This repo uses the following third-party libraries:

## Catch2
- Version: v3.16.1
- Repo: https://github.com/catchorg/Catch2/tree/v3.16.1
- License: https://github.com/catchorg/Catch2/blob/v3.16.1/LICENSE.txt
- Integration: CMake Git dependency.
- Modules that use it: none, only [unit tests](Tests) use it.

## TOML++
- Version: v3.5.1
- Repo: https://github.com/marzer/tomlplusplus/tree/v3.5.1
- License: https://github.com/marzer/tomlplusplus/blob/v3.5.1/LICENSE
- Integration: CMake Git dependency.
- Modules that use it:
	- [PonyTools.TextCompiler](Tools/TextCompiler)
	- [PonyTools.WorldDefinitionCompiler](Tools/WorldDefinitionCompiler)
	- [PonyTools.WorldDataSerializer](Tools/WorldDataSerializer)
	- [PonyTools.ResourcePacker](Tools/ResourcePacker)
