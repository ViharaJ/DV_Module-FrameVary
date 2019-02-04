# DV C++ Example Module

Example project for a Dynamic Vision module written in C++.
Use this as a starting point to develop your own DV modules.


### Getting started

**Configure, build and install:**
*(Make sure you have the newest DV installed)*

```sh
    cmake .
    make
    sudo make install
```

**Open in an IDE**

Most IDEs will support importing a project from cmake. Just import the projects `CMakeLists.txt` file.


**Change name**

1. Edit the line `project(dv_example_module_cpp C CXX)` in `CMakeLists.txt` to the name of your module.
2. Change the return value of the `getName` function in `ExampleModule.h`
3. Change the return value of the `getDescription` function in `ExampleModule.h`
4. Rename the class in `ExampleModule.h`. Make sure to rename the argument at the `registerModuleClass` invocation at the bottom of the file.


**Add a config option**
In the function `getConfigOptions` you get a map as an argument. You can set whatever entry
of the map to a config option of choice. Config options can be generated with
`caer::ConfigOption::integerOption`, `caer::ConfigOption::floatOption` etc.



