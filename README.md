# DV Toolkit C++ Example Module

Example project for a Dynamic Vision Toolkit module written in C++.
Use this as a starting point to develop your own DV Toolkit modules.

### Getting started

**Configure, build and install:**
*(Make sure you have the newest dv-runtime installed)*

```sh
 cmake -DCMAKE_INSTALL_PREFIX=/usr .
 make
 sudo make install
```

**Open in an IDE**

Most IDEs will support importing a project from cmake directly.
Just import the project's `CMakeLists.txt` file.

**Change name**

1. Edit the line `PROJECT(dv_example_module_cpp C CXX)` in `CMakeLists.txt` to the name of your module.
2. Ensure the proper inputs and outputs are defined with the `addInputs()` and `addOutputs()` static
functions in `ExampleModule.hpp`.
3. Change the return value of the `getDescription` static function in `ExampleModule.hpp`.
4. Rename the class in `ExampleModule.hpp`. Make sure to rename the argument at the `registerModuleClass`
invocation at the bottom of the file too.
5. Change the run() function in `ExampleModule.cpp` to implement your own algorithms.

**Add a configuration option**

In the static function `getConfigOptions` you get a map-like object as an argument. Use its `add(Key, ConfigOption)`
function to create new configuration options that can be used later on. Config options can be generated with
`dv::ConfigOption::intOption`, `dv::ConfigOption::floatOption` and so on.
