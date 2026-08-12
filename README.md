# hxsaucer

> [!WARNING]
> THIS LIBRARY IS STILL VERY MUCH WIP, AKA IT IS NOT PRODUCTION READY.
> USE AT YOUR OWN RIST!
> CONTRIBUTIONS ARE WELCOME :)

documentation is yet TBD, please check the test folder instead
<br>
also these bindings are being developed primarily in linux, windows compatibility has not yet been tested!

# Dev Setup

```sh
git clone https://github.com/Davvex87/hxsaucer.git hxsaucer --recurse-submodules
cd vendor/saucer
cmake -G "Ninja Multi-Config" -B build -S .
```

yes, cmake and ninja must be installed in order to build and fetch the dependencies

Note: for clang to work properly with vscode
- on Linux/MacOS:
```sh
cd project && bear -- haxelib run hxcpp Build.xml
```
- on Windows:
```sh
haxelib run hxcpp Build.xml > build.log
compiledb parse build.log
```

compiledb can be obtained through `pip install compiledb`

# Building ndll

```sh
cd project
haxelib run hxcpp Build.xml
```