![lens_web_logo](./static/lens_web_logo.png)



# **Lens C++ library**

**v4.5.0**



# Table of contents

- [Overview](#overview)
- [Versions](#versions)
- [Library files](#library-files)
- [Lens class description](#lens-class-description)
  - [Lens class declaration](#lens-class-declaration)
  - [getVersion method](#getversion-method)
  - [openLens method](#openlens-method)
  - [initLens method](#initlens-method)
  - [closeLens method](#closelens-method)
  - [isLensOpen method](#islensopen-method)
  - [isLensConnected method](#islensconnected-method)
  - [setParam method](#setparam-method)
  - [getParam method](#getparam-method)
  - [getParams method](#getparams-method)
  - [executeCommand method](#executecommand-method)
  - [addVideoFrame method](#addvideoframe-method)
  - [encodeSetParamCommand method](#encodesetparamcommand-method)
  - [encodeCommand method](#encodecommand-method)
  - [decodeCommand method](#decodecommand-method)
  - [decodeAndExecuteCommand method](#decodeandexecutecommand-method)
- [Data structures](#data-structures)
  - [LensCommand enum](#lenscommand-enum)
  - [LensParam enum](#lensparam-enum)
  - [FovPoint class](#fovpoint-class)
  - [LensParamsMask struct](#lensparamsmask-struct)
- [LensParams class description](#lensparams-class-description)
  - [LensParams class declaration](#lensparams-class-declaration)
  - [Serialize params](#serialize-params)
  - [Deserialize params](#deserialize-params)
  - [Read params from JSON file and write to JSON file](#read-params-from-json-file-and-write-to-json-file)
- [Build and connect to your project](#build-and-connect-to-your-project)
  - [Build stand alone](#build-stand-alone)
  - [CMake options](#cmake-options)
  - [Connect to your project](#connect-to-your-project)
- [Portability](#portability)
- [How to make custom implementation](#how-to-make-custom-implementation)
- [Example](#example)



# Overview

The **Lens** library is the common interface of lens controllers. A lens controller is a class which controls the zoom, the focus and the iris of one kind of lens hardware. It inherits the **Lens** class, and a program uses all lens controllers with the same methods, commands and parameters: a program which works with one lens works with another lens. The **Lens** class has no code for lens hardware. The library also encodes commands and parameters into data and decodes them, for example to control a lens from another computer, and reads and writes the parameters in the JSON format. The file **Lens.h** declares the **Lens** class, the enumerations [LensCommand](#lenscommand-enum) (IDs of the commands) and [LensParam](#lensparam-enum) (IDs of the parameters), the class [LensParams](#lensparams-class-description) (values of all parameters) and the structure [LensParamsMask](#lensparamsmask-struct). The library uses the C++17 standard and depends on the libraries [Frame](https://rapidpixel.constantrobotics.com/docs/Service/Frame.html) (video frames for the autofocus) and [ConfigReader](https://rapidpixel.constantrobotics.com/docs/Service/ConfigReader.html) (parameters in the JSON format). It is built with CMake for Linux (GCC and Clang) and for Windows (MSVC) and needs no other software in the operating system.

**Lens** is general-purpose software: it is not tied to any sector or application, and the developer of a program decides what the program does with it.



# Versions

**Table 1** - Library versions.

| Version | Release date | What's new                                                   |
| ------- | ------------ | ------------------------------------------------------------ |
| 1.0.0   | 21.10.2022   | First version                                                |
| 2.0.0   | 17.03.2023   | - Sub-repository **LensControllerDataStrctures** excluded.<br/>- Data structures moved to Lens.h file.<br/>- New parameters IDs added.<br/>- Description updated. |
| 3.0.0   | 23.04.2023   | - Methods signatures changed.                                |
| 3.1.0   | 08.05.2023   | - Added new parameters.                                      |
| 3.2.0   | 10.05.2023   | - Parameters list changed.                                   |
| 4.0.0   | 18.06.2023   | - Added **LensParams** class which contains lens controller parameters.<br/>- Added new methods to encode/decode lens control command.<br/>- Added new lens parameters.<br/>- Added tests. |
| 4.0.1   | 28.06.2023   | - ConfigReader submodule updated.<br />- Frame submodule updated. |
| 4.0.2   | 29.06.2023   | - Documentation updated.                                     |
| 4.0.3   | 01.07.2023   | - Documentation updated.<br />- Lens class comments in source code updated. |
| 4.1.0   | 11.07.2023   | - Added LensParamsMask for lens params masking.<br />- encode(...) method of LensParams class updated.<br />- Documentation updated. |
| 4.2.0   | 22.09.2023   | - Updated encode(...) and decode(...) methods of LensParams.<br />- Added decodeAndExecuteCommand(...) method.<br />- Added example of lens controller implementation. |
| 4.3.0   | 26.09.2023   | - getParams method updated.                                  |
| 4.3.1   | 13.11.2023   | - Frame class updated.                                       |
| 4.4.1   | 13.12.2023   | - Virtual destructor added.<br />- Frame class updated.      |
| 4.4.2   | 25.03.2024   | - Frame class updated.<br />- ConfigReader class updated.<br />- Documentation updated. |
| 4.4.3   | 21.05.2024   | - Frame class updated.<br />- ConfigReader class updated.<br />- Documentation updated. |
| 4.4.4   | 22.07.2024   | - Frame class updated.<br />- ConfigReader class updated.<br />- CMake updated. |
| 4.4.5   | 16.10.2026   | - Sub-repositories excluded: **Frame** and **ConfigReader** must be placed next to the library repository.<br />- Methods **encode(...)**, **decode(...)**, **encodeCommand(...)**, **encodeSetParamCommand(...)** and **decodeCommand(...)** reject nullptr arguments.<br />- Method **decode(...)** doesn't change the object if it returns FALSE, rejects data with unknown mask bits and decodes data with empty mask.<br />- Method **decodeCommand(...)** checks command and parameter IDs and doesn't change output arguments if it returns -1.<br />- Method **encode(...)** sets size to 0 if it returns FALSE.<br />- Fixed description of **focusFactorThreshold** and **autoAfRoiHeight** parameters.<br />- Compiler warning options and security options added to CMake files.<br />- Example of custom lens controller is thread-safe, checks values and sets **FOCUS_HW_FAR_LIMIT** parameter correctly.<br />- Test application updated.<br />- Documentation updated. |
| 4.4.6   | 21.11.2026   | - CMake: hardening flags are checked with -Werror, the build with Clang 15 for AArch64 has no warnings. |
| 4.5.0   | 01.01.2027   | - The encoded params and commands have a version of the format of their own, 4.4: programs with the library version 4.4.6 and with this version decode the data of each other. A program which compares the version bytes of the data with the macros `LENS_MAJOR_VERSION` and `LENS_MINOR_VERSION` must call the methods `decodeCommand(...)` and `decode(...)` instead: the macros have the version of the library, not the version of the format.<br />- The methods which return a result are marked `[[nodiscard]]`: the compiler gives a warning if the result is not used.<br />- The assignment operators of the **Lens** class cannot be called for a temporary object.<br />- Example program added.<br />- CMake option of the fuzz targets added.<br />- Code, tests and documentation follow the coding standards of the SDK. The behaviour and the encoded data are not changed. |



# Library files

The library is a CMake project. The files of the repository:

```xml
CMakeLists.txt ------------------- Main CMake file of the repository.
README.md ------------------------ Documentation of the library.
.clang-tidy ---------------------- Configuration of the static analysis.
.gitignore ----------------------- List of files which are not stored in the repository.
src ------------------------------ Source code of the library.
    CMakeLists.txt --------------- CMake file of the library.
    Lens.h ----------------------- Header file with the interface class and the data structures.
    Lens.cpp --------------------- Source code file of the library.
    LensVersion.h ---------------- Header file with the version of the library.
    LensVersion.h.in ------------- File for CMake to generate the version header file.
test ----------------------------- Test application.
    CMakeLists.txt --------------- CMake file of the test application.
    main.cpp --------------------- Source code file of the test application.
    fuzz ------------------------- Fuzz targets.
        CMakeLists.txt ----------- CMake file of the fuzz targets.
        FuzzDecode.cpp ----------- Fuzz target of the LensParams::decode(...) method.
        FuzzDecodeCommand.cpp ---- Fuzz target of the Lens::decodeCommand(...) method.
example -------------------------- Example of a lens controller and of its usage.
    CMakeLists.txt --------------- CMake file of the example.
    CustomLens.h ----------------- Header file of the example of a lens controller.
    CustomLens.cpp --------------- Source code file of the example of a lens controller.
    CustomLensVersion.h ---------- Header file with the version of the example.
    CustomLensVersion.h.in ------- File for CMake to generate the version header file.
    main.cpp --------------------- Source code file of the program which uses the lens controller.
static --------------------------- Images of the documentation.
    lens_web_logo.png ------------ Image at the beginning of this document.
```



# Lens class description



## Lens class declaration

The **Lens** class is declared in the **Lens.h** file in the namespace **rapidpixel**. It is an abstract class without data: a program makes an object of a class which inherits it (see [How to make custom implementation](#how-to-make-custom-implementation)). The static methods can be called from any thread and do not wait. The other methods are defined by the lens controller: they must be safe for calls from several threads, and how long they can wait depends on the lens hardware. Class declaration:

```cpp
class Lens
{
public:

    /// Destructor.
    virtual ~Lens() = default;

    /// Get the version of the library.
    [[nodiscard]] static std::string getVersion();

    /// Open the lens controller.
    [[nodiscard]] virtual bool openLens(std::string initString) = 0;

    /// Open the lens controller with a set of params.
    [[nodiscard]] virtual bool initLens(LensParams& params) = 0;

    /// Close the lens controller.
    virtual void closeLens() = 0;

    /// Get the open status of the lens controller.
    [[nodiscard]] virtual bool isLensOpen() = 0;

    /// Get the connection status.
    [[nodiscard]] virtual bool isLensConnected() = 0;

    /// Set the value of a param.
    [[nodiscard]] virtual bool setParam(LensParam id, float value) = 0;

    /// Get the value of a param.
    [[nodiscard]] virtual float getParam(LensParam id) = 0;

    /// Get all params.
    virtual void getParams(LensParams& params) = 0;

    /// Execute a command.
    [[nodiscard]] virtual bool executeCommand(
            LensCommand id, float arg = 0.0f) = 0;

    /// Add a video frame for the autofocus.
    virtual void addVideoFrame(Frame& frame) = 0;

    /// Encode a command which sets a param.
    static void encodeSetParamCommand(
            uint8_t* data, int32_t& size, LensParam id, float value);

    /// Encode a command.
    static void encodeCommand(
            uint8_t* data, int32_t& size, LensCommand id, float arg = 0.0f);

    /// Decode a command encoded by encodeCommand(...) or
    /// encodeSetParamCommand(...) method.
    [[nodiscard]] static int32_t decodeCommand(
            uint8_t* data, int32_t size, LensParam& paramId,
            LensCommand& commandId, float& value);

    /// Decode a command and execute it: a command is executed as
    /// executeCommand(...) does, a param is set as setParam(...) does.
    [[nodiscard]] virtual bool decodeAndExecuteCommand(
            uint8_t* data, int32_t size) = 0;

protected:

    /// Default constructor.
    Lens() = default;

    /// Copy constructor.
    Lens(const Lens&) = default;

    /// Move constructor.
    Lens(Lens&&) noexcept = default;

    /// Copy assignment operator.
    Lens& operator=(const Lens&) & = default;

    /// Move assignment operator.
    Lens& operator=(Lens&&) & noexcept = default;
};
```



## getVersion method

The **getVersion()** method returns the version of the library. The method is static: it is called without an object of the class, from any thread. A lens controller can have a method **getVersion()** of its own for its own version. Method declaration:

```cpp
[[nodiscard]] static std::string getVersion();
```

**Returns:** string of the version in the form "MAJOR.MINOR.PATCH".

Example:

```cpp
std::cout << "Lens version: " << rapidpixel::Lens::getVersion() << std::endl;
```

Console output:

```bash
Lens version: 4.5.0
```



## openLens method

The **openLens(...)** method opens the lens controller with an initialization string. A lens controller usually connects to the lens hardware and sets all other parameters to their default values. The method is used instead of the [initLens(...)](#initlens-method) method. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool openLens(std::string initString) = 0;
```

| Parameter  | Description                                                  |
| ---------- | ------------------------------------------------------------ |
| initString | Initialization string. A lens controller can have its own format of the string, but it is recommended to divide the parts of the string by the symbol ';'. Recommended format for a controller which uses a serial port: **"/dev/ttyUSB0;9600;100"** ("/dev/ttyUSB0" - name of the serial port, "9600" - baudrate, "100" - timeout of reading from the port). |

**Returns:** TRUE if the lens controller is open or FALSE if not.



## initLens method

The **initLens(...)** method opens the lens controller with a set of parameters. The method is used instead of the [openLens(...)](#openlens-method) method when the parameters have other values than the default values: the initialization string is the field **initString** of the [LensParams](#lensparams-class-description) class. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool initLens(LensParams& params) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| params    | Parameters of the lens controller ([LensParams](#lensparams-class-description) class). The lens controller checks the values. |

**Returns:** TRUE if the lens controller is open or FALSE if not.



## closeLens method

The **closeLens()** method closes the connection to the lens hardware. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
virtual void closeLens() = 0;
```



## isLensOpen method

The **isLensOpen()** method returns the open status. The status shows if the lens controller is open, it does not show if the lens hardware answers. For example, a lens controller opened its serial port, but the lens has no power: the open status is TRUE, the [connection status](#islensconnected-method) is FALSE. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool isLensOpen() = 0;
```

**Returns:** TRUE if the lens controller is open or FALSE if not.



## isLensConnected method

The **isLensConnected()** method returns the connection status: it shows if the lens controller has data exchange with the lens hardware. The status of a lens controller which is not open is FALSE. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool isLensConnected() = 0;
```

**Returns:** TRUE if the lens controller has data exchange with the lens hardware or FALSE if not.



## setParam method

The **setParam(...)** method sets the value of a parameter. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool setParam(LensParam id, float value) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| id        | ID of the parameter according to [LensParam](#lensparam-enum) enum. |
| value     | Value of the parameter. The valid values depend on the parameter (see [LensParam](#lensparam-enum) enum) and on the lens controller. |

**Returns:** TRUE if the parameter is set or FALSE if not.



## getParam method

The **getParam(...)** method returns the value of a parameter. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual float getParam(LensParam id) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| id        | ID of the parameter according to [LensParam](#lensparam-enum) enum. |

**Returns:** value of the parameter or **-1** if the parameter does not exist in the lens controller.



## getParams method

The **getParams(...)** method returns the values of all parameters. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
virtual void getParams(LensParams& params) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| params    | Output object of the [LensParams](#lensparams-class-description) class. |



## executeCommand method

The **executeCommand(...)** method executes a command. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool executeCommand(
        LensCommand id, float arg = 0.0f) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| id        | ID of the command according to [LensCommand](#lenscommand-enum) enum. |
| arg       | Argument of the command. The commands which need an argument are described in [LensCommand](#lenscommand-enum) enum. |

**Returns:** TRUE if the command is executed (the lens controller accepted it) or FALSE if not.



## addVideoFrame method

The **addVideoFrame(...)** method gives a video frame to a lens controller which calculates the autofocus from the video: it calculates the focus factor of the autofocus ROI (parameter **FOCUS_FACTOR**, see the [getParam(...)](#getparam-method) method). A program calls the method for every captured frame. A lens controller which has no autofocus of this kind ignores the frame. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
virtual void addVideoFrame(Frame& frame) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| frame     | Video frame ([Frame](https://rapidpixel.constantrobotics.com/docs/Service/Frame.html) class). The lens controller does not change the frame. |



## encodeSetParamCommand method

The **encodeSetParamCommand(...)** method encodes a command which sets a parameter. A program which controls a lens on another computer sends the encoded data over its communication channel, and the program with the lens controller executes it with the [decodeAndExecuteCommand(...)](#decodeandexecutecommand-method) method. The ID and the value are not checked. The method is static: it is called without an object of the class, from any thread. Method declaration:

```cpp
static void encodeSetParamCommand(
        uint8_t* data, int32_t& size, LensParam id, float value);
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| data      | Pointer to the buffer for the encoded command. The buffer must have at least 11 bytes: the method cannot check its size. If nullptr nothing is encoded. The pointer is used only during the call. |
| size      | Output value: size of the encoded command. It is 11 bytes, or 0 if **data** is nullptr. |
| id        | ID of the parameter according to [LensParam](#lensparam-enum) enum. |
| value     | Value of the parameter.                                      |

**Table 2** - Data of an encoded command. The numbers of 4 bytes are stored with the least significant byte first.

| Position | Size, bytes | Value                                                        |
| -------- | ----------- | ------------------------------------------------------------ |
| 0        | 1           | Type of the command: **0x00** - a command ([encodeCommand(...)](#encodecommand-method) method), **0x01** - a command which sets a parameter. |
| 1        | 1           | Major version of the format: 4. The version of the format is not the version of the library. |
| 2        | 1           | Minor version of the format: 4.                              |
| 3        | 4           | ID: the value of [LensCommand](#lenscommand-enum) enum or of [LensParam](#lensparam-enum) enum. |
| 7        | 4           | Argument of the command or value of the parameter: IEEE 754 single precision value. |

Example:

```cpp
constexpr size_t COMMAND_SIZE{11U};
constexpr float FOCUS_SPEED{75.0f};
std::array<uint8_t, COMMAND_SIZE> data{};
int32_t size{0};
rapidpixel::Lens::encodeSetParamCommand(
        data.data(),
        size,
        rapidpixel::LensParam::FOCUS_SPEED,
        FOCUS_SPEED);
std::cout << "Size of the command: " << size << " bytes" << std::endl;
```

Console output:

```bash
Size of the command: 11 bytes
```



## encodeCommand method

The **encodeCommand(...)** method encodes a command. The data has the format of **Table 2**. A program which controls a lens on another computer sends the encoded data over its communication channel, and the program with the lens controller executes it with the [decodeAndExecuteCommand(...)](#decodeandexecutecommand-method) method. The ID and the argument are not checked. The method is static: it is called without an object of the class, from any thread. Method declaration:

```cpp
static void encodeCommand(
        uint8_t* data, int32_t& size, LensCommand id, float arg = 0.0f);
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| data      | Pointer to the buffer for the encoded command. The buffer must have at least 11 bytes: the method cannot check its size. If nullptr nothing is encoded. The pointer is used only during the call. |
| size      | Output value: size of the encoded command. It is 11 bytes, or 0 if **data** is nullptr. |
| id        | ID of the command according to [LensCommand](#lenscommand-enum) enum. |
| arg       | Argument of the command. A command without an argument is encoded with the default value. |

Example:

```cpp
constexpr size_t COMMAND_SIZE{11U};
constexpr float ZOOM_POS{1000.0f};
std::array<uint8_t, COMMAND_SIZE> data{};
int32_t size{0};
rapidpixel::Lens::encodeCommand(
        data.data(),
        size,
        rapidpixel::LensCommand::ZOOM_TO_POS,
        ZOOM_POS);
std::cout << "Size of the command: " << size << " bytes" << std::endl;
```

Console output:

```bash
Size of the command: 11 bytes
```



## decodeCommand method

The **decodeCommand(...)** method decodes a command which the [encodeCommand(...)](#encodecommand-method) or [encodeSetParamCommand(...)](#encodesetparamcommand-method) method encoded. The data is not trusted: the method checks the size, the type, the version and the ID before it sets the output parameters. It accepts only data with the version of the format of **Table 2**. The library versions 4.4.x write the same version of the format. The value is not checked: the lens controller checks it before use. The method is static: it is called without an object of the class, from any thread. Method declaration:

```cpp
[[nodiscard]] static int32_t decodeCommand(
        uint8_t* data, int32_t size, LensParam& paramId,
        LensCommand& commandId, float& value);
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| data      | Pointer to the encoded command. Must not be nullptr. The method does not change the data. The pointer is used only during the call. |
| size      | Size of the encoded command, bytes. Must be 11.              |
| paramId   | Output value: ID of the parameter according to [LensParam](#lensparam-enum) enum. It is set only if the method returns **1**. |
| commandId | Output value: ID of the command according to [LensCommand](#lenscommand-enum) enum. It is set only if the method returns **0**. |
| value     | Output value: argument of the command or value of the parameter. It is not changed if the method returns **-1**. |

**Returns:** **0** if a command is decoded, **1** if a command which sets a parameter is decoded or **-1** if the data is not valid (the pointer is nullptr, the size is not 11 bytes, the type or the version is not the one of **Table 2**, or the ID is not an ID of [LensCommand](#lenscommand-enum) or [LensParam](#lensparam-enum) enum).

Example:

```cpp
// Encode a command.
constexpr size_t COMMAND_SIZE{11U};
constexpr float ZOOM_POS{1000.0f};
std::array<uint8_t, COMMAND_SIZE> data{};
int32_t size{0};
rapidpixel::Lens::encodeCommand(
        data.data(),
        size,
        rapidpixel::LensCommand::ZOOM_TO_POS,
        ZOOM_POS);

// Decode the command.
rapidpixel::LensParam paramId{rapidpixel::LensParam::ZOOM_POS};
rapidpixel::LensCommand commandId{rapidpixel::LensCommand::ZOOM_TELE};
float value{0.0f};
const int32_t result{rapidpixel::Lens::decodeCommand(
        data.data(),
        size,
        paramId,
        commandId,
        value)};
if ((result == 0) && (commandId == rapidpixel::LensCommand::ZOOM_TO_POS))
{
    std::cout << "Move zoom to position " << value << std::endl;
}
```

Console output:

```bash
Move zoom to position 1000
```



## decodeAndExecuteCommand method

The **decodeAndExecuteCommand(...)** method decodes a command which the [encodeCommand(...)](#encodecommand-method) or [encodeSetParamCommand(...)](#encodesetparamcommand-method) method encoded and executes it: a command is executed as the [executeCommand(...)](#executecommand-method) method does, and a parameter is set as the [setParam(...)](#setparam-method) method does. A lens controller defines the method in such a way that it can be called from any thread. Method declaration:

```cpp
[[nodiscard]] virtual bool decodeAndExecuteCommand(
        uint8_t* data, int32_t size) = 0;
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| data      | Pointer to the encoded command. The pointer is used only during the call. |
| size      | Size of the encoded command, bytes.                          |

**Returns:** TRUE if the command is decoded and executed or FALSE if not (the data is not a valid command, see the [decodeCommand(...)](#decodecommand-method) method, or the lens controller does not accept the command).

The method of the lens controller in the folder **example**:

```cpp
bool rapidpixel::CustomLens::decodeAndExecuteCommand(
        uint8_t* data, int32_t size)
{
    // The decoder checks the pointer, the size, the version and the ID.
    LensCommand commandId{LensCommand::ZOOM_TELE};
    LensParam paramId{LensParam::ZOOM_POS};
    float value{0.0f};
    const int32_t dataType{
        Lens::decodeCommand(data, size, paramId, commandId, value)};

    bool result{false};
    if (dataType == 0)
    {
        result = executeCommand(commandId, value);
    }
    else if (dataType == 1)
    {
        result = setParam(paramId, value);
    }
    else
    {
        // The data is not a command: nothing is executed.
    }

    return result;
}
```



# Data structures



## LensCommand enum

The enum lists the commands of a lens controller. It is declared in the **Lens.h** file. A lens controller can support a part of the commands: the [executeCommand(...)](#executecommand-method) method returns FALSE for the others. Enum declaration:

```cpp
enum class LensCommand : int32_t
{
    /// Move zoom tele (in).
    ZOOM_TELE = 1,
    /// Move zoom wide (out).
    ZOOM_WIDE,
    /// Move zoom to position.
    ZOOM_TO_POS,
    /// Stop zoom moving including stop zoom to position command.
    ZOOM_STOP,
    /// Move focus far.
    FOCUS_FAR,
    /// Move focus near.
    FOCUS_NEAR,
    /// Move focus to position.
    FOCUS_TO_POS,
    /// Stop focus moving including stop focus to position command.
    FOCUS_STOP,
    /// Move iris open.
    IRIS_OPEN,
    /// Move iris close.
    IRIS_CLOSE,
    /// Move iris to position.
    IRIS_TO_POS,
    /// Stop iris moving including stop iris to position command.
    IRIS_STOP,
    /// Start autofocus.
    AF_START,
    /// Stop autofocus.
    AF_STOP,
    /// Restart lens controller.
    RESTART,
    /// Detect zoom and focus hardware ranges.
    DETECT_HW_RANGES
};
```

**Table 3** - Commands of a lens controller.

| Command          | Description                                                  |
| ---------------- | ------------------------------------------------------------ |
| ZOOM_TELE        | Move zoom tele (in). Command doesn't have arguments. User should be able to set zoom movement speed via lens parameters. |
| ZOOM_WIDE        | Move zoom wide (out). Command doesn't have arguments. User should be able to set zoom movement speed via lens parameters. |
| ZOOM_TO_POS      | Move zoom to position. Lens controller should have zoom range from 0 (full wide) to 65535 (full tele) regardless of the hardware value of the zoom position. If the minimum and maximum zoom position limits are set by the user in the lens parameters, the range of the hardware zoom position must be scaled to the user space 0-65535 range. Command argument: zoom position 0-65535. User should be able to set zoom movement speed via lens parameters. |
| ZOOM_STOP        | Stop zoom moving including stop zoom to position command.    |
| FOCUS_FAR        | Move focus far. Command doesn't have arguments. User should be able to set focus movement speed via lens parameters. |
| FOCUS_NEAR       | Move focus near. Command doesn't have arguments. User should be able to set focus movement speed via lens parameters. |
| FOCUS_TO_POS     | Move focus to position. Lens controller should have focus range from 0 (full near) to 65535 (full far) regardless of the hardware value of the focus position. If the minimum and maximum focus position limits are set by the user in the lens parameters, the range of the hardware focus position must be scaled to the 0-65535 user space range. Command argument: focus position 0-65535. User should be able to set focus movement speed via lens parameters. |
| FOCUS_STOP       | Stop focus moving including stop focus to position command.  |
| IRIS_OPEN        | Move iris open. Command doesn't have arguments. User should be able to set iris movement speed via lens parameters. |
| IRIS_CLOSE       | Move iris close. Command doesn't have arguments. User should be able to set iris movement speed via lens parameters. |
| IRIS_TO_POS      | Move iris to position. Lens controller should have iris range from 0 (full close) to 65535 (full open) regardless of the hardware value of the iris position. If the minimum and maximum iris position limits are set by the user in the lens parameters, the range of the hardware iris position must be scaled to the 0-65535 user space range. Command argument: iris position 0-65535. User should be able to set iris movement speed via lens parameters. |
| IRIS_STOP        | Stop iris moving including stop iris to position command. Command doesn't have arguments. |
| AF_START         | Start autofocus. Command doesn't have arguments.             |
| AF_STOP          | Stop autofocus. Command doesn't have arguments.              |
| RESTART          | Restart lens controller.                                     |
| DETECT_HW_RANGES | Detect zoom and focus hardware ranges. After execution this command the lens controller should automatically set at least parameters (LensParam enum): ZOOM_HW_TELE_LIMIT, ZOOM_HW_WIDE_LIMIT, FOCUS_HW_FAR_LIMIT and FOCUS_HW_NEAR_LIMIT. |



## LensParam enum

The enum lists the parameters of a lens controller. It is declared in the **Lens.h** file. A lens controller can support a part of the parameters. The methods [setParam(...)](#setparam-method) and [getParam(...)](#getparam-method) set and return one parameter, and the fields of the [LensParams](#lensparams-class-description) class hold the values of all parameters. Enum declaration:

```cpp
enum class LensParam : int32_t
{
    /// Zoom position.
    ZOOM_POS = 1,
    /// Hardware zoom position.
    ZOOM_HW_POS,
    /// Focus position.
    FOCUS_POS,
    /// Hardware focus position.
    FOCUS_HW_POS,
    /// Iris position.
    IRIS_POS,
    /// Hardware iris position.
    IRIS_HW_POS,
    /// Focus mode.
    FOCUS_MODE,
    /// Filter mode.
    FILTER_MODE,
    /// Autofocus ROI top-left corner horizontal position in pixels.
    AF_ROI_X0,
    /// Autofocus ROI top-left corner vertical position in pixels.
    AF_ROI_Y0,
    /// Autofocus ROI bottom-right corner horizontal position in pixels.
    AF_ROI_X1,
    /// Autofocus ROI bottom-right corner vertical position in pixels.
    AF_ROI_Y1,
    /// Zoom speed.
    ZOOM_SPEED,
    /// Zoom hardware speed.
    ZOOM_HW_SPEED,
    /// Maximum zoom hardware speed.
    ZOOM_HW_MAX_SPEED,
    /// Focus speed.
    FOCUS_SPEED,
    /// Focus hardware speed.
    FOCUS_HW_SPEED,
    /// Maximum focus hardware speed.
    FOCUS_HW_MAX_SPEED,
    /// Iris speed.
    IRIS_SPEED,
    /// Iris hardware speed.
    IRIS_HW_SPEED,
    /// Maximum iris hardware speed.
    IRIS_HW_MAX_SPEED,
    /// Zoom hardware tele limit.
    ZOOM_HW_TELE_LIMIT,
    /// Zoom hardware wide limit.
    ZOOM_HW_WIDE_LIMIT,
    /// Focus hardware far limit.
    FOCUS_HW_FAR_LIMIT,
    /// Focus hardware near limit.
    FOCUS_HW_NEAR_LIMIT,
    /// Iris hardware open limit.
    IRIS_HW_OPEN_LIMIT,
    /// Iris hardware close limit.
    IRIS_HW_CLOSE_LIMIT,
    /// Focus factor if it was calculated.
    FOCUS_FACTOR,
    /// Lens connection status.
    IS_CONNECTED,
    /// Focus hardware speed in autofocus mode.
    FOCUS_HW_AF_SPEED,
    /// Threshold for changes of focus factor to start refocus.
    FOCUS_FACTOR_THRESHOLD,
    /// Timeout for automatic refocus in seconds.
    REFOCUS_TIMEOUT_SEC,
    /// Flag about active autofocus algorithm.
    AF_IS_ACTIVE,
    /// Iris mode.
    IRIS_MODE,
    /// ROI width (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically.
    AUTO_AF_ROI_WIDTH,
    /// ROI height (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically.
    AUTO_AF_ROI_HEIGHT,
    /// Video frame border size (along vertical and horizontal axes).
    AUTO_AF_ROI_BORDER,
    /// AF ROI mode (write/read).
    AF_ROI_MODE,
    /// Lens extender mode.
    EXTENDER_MODE,
    /// Lens stabilization mode.
    STABILIZER_MODE,
    /// Autofocus range.
    AF_RANGE,
    /// Current horizontal field of view, degrees.
    X_FOV_DEG,
    /// Current vertical field of view, degrees.
    Y_FOV_DEG,
    /// Logging mode.
    LOG_MODE,
    /// Lens temperature, degree.
    TEMPERATURE,
    /// Lens controller initialization status.
    IS_OPEN,
    /// Lens type.
    TYPE,
    /// Lens custom parameter.
    CUSTOM_1,
    /// Lens custom parameter.
    CUSTOM_2,
    /// Lens custom parameter.
    CUSTOM_3
};
```

**Table 4** - Parameters of a lens controller. The [setParam(...)](#setparam-method) method does not set a parameter with the access "read only".

| Parameter              | Access       | Description                                                  |
| ---------------------- | ------------ | ------------------------------------------------------------ |
| ZOOM_POS               | read / write | Zoom position. Setting a parameter is equivalent to the command ZOOM_TO_POS. Lens controller should have zoom range from 0 (full wide) to 65535 (full tele) regardless of the hardware value of the zoom position. If the minimum and maximum zoom position limits are set by the user in the lens parameters, the range of the hardware zoom position must be scaled to the user space 0-65535 range. Parameter value: zoom position 0-65535. User should be able to set zoom movement speed via lens parameters. |
| ZOOM_HW_POS            | read / write | Hardware zoom position. Parameter value depends on implementation and lens hardware. |
| FOCUS_POS              | read / write | Focus position. Setting a parameter is equivalent to the command FOCUS_TO_POS. Lens controller should have focus range from 0 (full near) to 65535 (full far) regardless of the hardware value of the focus position. If the minimum and maximum focus position limits are set by the user in the lens parameters, the range of the hardware focus position must be scaled to the 0-65535 user space range. Parameter value: focus position 0-65535. User should be able to set focus movement speed via lens parameters. |
| FOCUS_HW_POS           | read / write | Hardware focus position. Parameter value depends on implementation and lens hardware. |
| IRIS_POS               | read / write | Iris position. Setting a parameter is equivalent to the command IRIS_TO_POS. Lens controller should have iris range from 0 (full close) to 65535 (full open) regardless of the hardware value of the iris position. If the minimum and maximum iris position limits are set by the user in the lens parameters, the range of the hardware iris position must be scaled to the 0-65535 user space range. Parameter value: iris position 0-65535. User should be able to set iris movement speed via lens parameters. |
| IRIS_HW_POS            | read / write | Hardware iris position. Parameter value depends on particular lens controller. |
| FOCUS_MODE             | read / write | Focus mode. Parameter value depends on implementation but it is recommended to keep default values: 0 - Manual focus control, 1 - Auto focus control. |
| FILTER_MODE            | read / write | Filter mode. Parameter value depends on implementation but it is recommended to keep default values: 0 - Filter on, 1 - Filter off. |
| AF_ROI_X0              | read / write | Autofocus ROI top-left corner horizontal position in pixels. Autofocus ROI is rectangle. |
| AF_ROI_Y0              | read / write | Autofocus ROI top-left corner vertical position in pixels. Autofocus ROI is rectangle. |
| AF_ROI_X1              | read / write | Autofocus ROI bottom-right corner horizontal position in pixels. Autofocus ROI is rectangle. |
| AF_ROI_Y1              | read / write | Autofocus ROI bottom-right corner vertical position in pixels. Autofocus ROI is rectangle. |
| ZOOM_SPEED             | read / write | Zoom speed. Lens controller should have zoom speed range from 0 to 100% of max hardware zoom speed (parameter ZOOM_HW_MAX_SPEED). If the user sets a new parameter value of the ZOOM_HW_SPEED the parameter ZOOM_SPEED must be updated automatically. Formula for calculating speed: ZOOM_SPEED = ( ZOOM_HW_SPEED / ZOOM_HW_MAX_SPEED) * 100. |
| ZOOM_HW_SPEED          | read / write | Zoom hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= ZOOM_HW_MAX_SPEED parameter. If the user sets a new parameter value of the ZOOM_SPEED parameter the parameter ZOOM_HW_SPEED must be updated automatically. Formula for calculating hardware speed: ZOOM_HW_SPEED = ( ZOOM_SPEED / 100 ) * ZOOM_HW_MAX_SPEED. |
| ZOOM_HW_MAX_SPEED      | read / write | Maximum zoom hardware speed. Value depends on implementation. If user sets new ZOOM_HW_MAX_SPEED value the parameter ZOOM_SPEED must be updated automatically. If new value of ZOOM_HW_MAX_SPEED parameter will be less than ZOOM_HW_SPEED the parameter ZOOM_HW_SPEED must be reduced automatically. |
| FOCUS_SPEED            | read / write | Focus speed. Lens controller should have focus speed range from 0 to 100% of max hardware focus speed (parameter FOCUS_HW_MAX_SPEED). If the user sets a new parameter value of the FOCUS_HW_SPEED the parameter FOCUS_SPEED must be updated automatically. Formula for calculating speed: FOCUS_SPEED = ( FOCUS_HW_SPEED / FOCUS_HW_MAX_SPEED) * 100. |
| FOCUS_HW_SPEED         | read / write | Focus hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= FOCUS_HW_MAX_SPEED parameter. If the user sets a new parameter value of the FOCUS_SPEED parameter the parameter FOCUS_HW_SPEED must be updated automatically. Formula for calculating hardware speed: FOCUS_HW_SPEED = ( FOCUS_SPEED / 100 ) * FOCUS_HW_MAX_SPEED. |
| FOCUS_HW_MAX_SPEED     | read / write | Maximum focus hardware speed. Value depends on implementation. If user sets new FOCUS_HW_MAX_SPEED value the parameters FOCUS_SPEED and FOCUS_HW_SPEED must be updated by lens controller automatically. If new value of FOCUS_HW_MAX_SPEED parameter will be less than FOCUS_HW_SPEED the parameter FOCUS_HW_SPEED must be reduced automatically. |
| IRIS_SPEED             | read / write | Iris speed. Lens controller should have iris speed range from 0 to 100% of max hardware iris speed (parameter IRIS_HW_MAX_SPEED). If the user sets a new parameter value of the IRIS_HW_SPEED the parameter IRIS_SPEED must be updated automatically. Formula for calculating speed: IRIS_SPEED = ( IRIS_HW_SPEED / IRIS_HW_MAX_SPEED) * 100. |
| IRIS_HW_SPEED          | read / write | Iris hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= IRIS_HW_MAX_SPEED parameter. If the user sets a new parameter value of the IRIS_SPEED parameter the parameter IRIS_HW_SPEED must be updated automatically. Formula for calculating hardware speed: IRIS_HW_SPEED = ( IRIS_SPEED / 100 ) * IRIS_HW_MAX_SPEED. |
| IRIS_HW_MAX_SPEED      | read / write | Maximum iris hardware speed. Value depends on implementation. If user sets new IRIS_HW_MAX_SPEED value the parameters IRIS_SPEED and IRIS_HW_SPEED must be updated automatically. If new value of IRIS_HW_MAX_SPEED parameter will be less than IRIS_HW_SPEED the parameter IRIS_HW_SPEED must be reduced automatically. |
| ZOOM_HW_TELE_LIMIT     | read / write | Zoom hardware tele limit. Value depends on implementation and lens hardware. Lens controller should control zoom position. Lens controller should stop zoom moving if hardware zoom position will be out of limits. |
| ZOOM_HW_WIDE_LIMIT     | read / write | Zoom hardware wide limit. Value depends on implementation and lens hardware. Lens controller should control zoom position. Lens controller should stop zoom moving if hardware zoom position will be out of limits. |
| FOCUS_HW_FAR_LIMIT     | read / write | Focus hardware far limit. Value depends on implementation and lens hardware. Lens controller should control focus position. Lens controller should stop focus moving if hardware focus position will be out of limits. |
| FOCUS_HW_NEAR_LIMIT    | read / write | Focus hardware near limit. Value depends on implementation and lens hardware. Lens controller should control focus position. Lens controller should stop focus moving if hardware focus position will be out of limits. |
| IRIS_HW_OPEN_LIMIT     | read / write | Iris hardware open limit. Value depends on implementation and lens hardware. Lens controller should control iris position. Lens controller should stop iris moving if hardware iris position will be out of limits. |
| IRIS_HW_CLOSE_LIMIT    | read / write | Iris hardware close limit. Value depends on implementation and lens hardware. Lens controller should control iris position. Lens controller should stop iris moving if hardware iris position will be out of limits. |
| FOCUS_FACTOR           | read only    | Focus factor if it was calculated. If not calculated must be -1. Value depends on particular lens controller. |
| IS_CONNECTED           | read only    | Lens connection status. Connection status shows if the lens controller has data exchange with lens equipment. For example, if lens has serial port lens controller connects to serial port (opens serial port file in OS) but lens can be not active (no power). In this case connection status shows that lens controller doesn't have data exchange with lens equipment (the value is 0). If lens controller has data exchange with lens equipment the value is 1. If lens controller not initialize the connection status always FALSE. Value: 0 - not connected. 1 - connected. |
| FOCUS_HW_AF_SPEED      | read / write | Focus hardware speed in autofocus mode. Value depends on implementation and lens hardware. |
| FOCUS_FACTOR_THRESHOLD | read / write | Threshold for changes of focus factor to start refocus. Value: 0% - no check, 100% - changing x2. |
| REFOCUS_TIMEOUT_SEC    | read / write | Timeout for automatic refocus in seconds. Value: 0 - no automatic refocus, 100000 - maximum value. |
| AF_IS_ACTIVE           | read only    | Flag about active autofocus algorithm. Value: 0 - autofocus not working, 1 - working. |
| IRIS_MODE              | read / write | Iris mode. Value depends on implementation but it is recommended to keep default values: 0 - manual iris control, 1 - auto iris control. |
| AUTO_AF_ROI_WIDTH      | read / write | ROI width (pixels) for autofocus algorithm when lens controller detects ROI position automatically. Value: from 8 to (video frame width - AUTO_AF_ROI_BORDER * 2). |
| AUTO_AF_ROI_HEIGHT     | read / write | ROI height (pixels) for autofocus algorithm when lens controller detects ROI position automatically. Value: from 8 to (video frame height - AUTO_AF_ROI_BORDER * 2). |
| AUTO_AF_ROI_BORDER     | read / write | Video frame border size (along vertical and horizontal axes). Value: border size from 0 to video frame min(video frame width/height) / 2. |
| AF_ROI_MODE            | read / write | AF ROI mode. Value: 0 - Manual position, 1 - Auto position.  |
| EXTENDER_MODE          | read / write | Lens extender mode. Value depends on implementation but it is recommended to keep default values: 0 - no extender, 1 - x2 extender. |
| STABILIZER_MODE        | read / write | Lens stabilization mode. Value depends on implementation but it is recommended to keep default values: 0 - no stabilization, 1 - stabilization. |
| AF_RANGE               | read / write | Autofocus range. Value depends on implementation.            |
| X_FOV_DEG              | read only    | Current horizontal field of view, degrees. Field of view is calculated by lens controller according to initial params or by reading directly from lens hardware. |
| Y_FOV_DEG              | read only    | Current vertical field of view, degrees. Field of view is calculated by lens controller according to initial params or by reading directly from lens hardware. |
| LOG_MODE               | read / write | Logging mode. Values: 0 - Disable, 1 - Only file, 2 - Only terminal, 3 - File and terminal. |
| TEMPERATURE            | read only    | Lens temperature, degree.                                    |
| IS_OPEN                | read only    | Lens controller initialization status. Open status shows if the lens controller initialized or not but doesn't show if lens controller has communication with lens equipment. For example, if lens has serial port lens controller connects to serial port (opens serial port file in OS) but lens can be not active (no power). In this case open status just shows that lens controller has opened serial port. Values: 0 - not open (not initialized), 1 - open (initialized). |
| TYPE                   | read / write | Lens type. Value depends on implementation. Type allows to lens initialize necessary parameters for particular lens hardware. |
| CUSTOM_1               | read / write | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. |
| CUSTOM_2               | read / write | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. |
| CUSTOM_3               | read / write | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. |



## FovPoint class

The class is one point of the table of the field of view: the field of view which the lens has at one hardware position of the zoom. A lens controller calculates the field of view between the points of the field **fovPoints** of the [LensParams](#lensparams-class-description) class. The class is declared in the **Lens.h** file. Class declaration:

```cpp
class FovPoint
{
public:

    /// Hardware zoom position.
    int32_t hwZoomPos{0};
    /// Horizontal field of view, degrees.
    float xFovDeg{0.0f};
    /// Vertical field of view, degrees.
    float yFovDeg{0.0f};

    /// Macro from ConfigReader to make the point readable/writable from JSON.
    JSON_READABLE(FovPoint, hwZoomPos, xFovDeg, yFovDeg)
};
```



## LensParamsMask struct

The structure selects the fields of the [LensParams](#lensparams-class-description) class which the **encode(...)** method writes: a field is encoded if the flag with its name is true. The structure is declared in the **Lens.h** file. The fields **initString** and **fovPoints** have no flags: they are never encoded. Structure declaration:

```cpp
struct LensParamsMask
{
    /// Serialize zoomPos field.
    bool zoomPos{true};
    /// Serialize zoomHwPos field.
    bool zoomHwPos{true};
    /// Serialize focusPos field.
    bool focusPos{true};
    /// Serialize focusHwPos field.
    bool focusHwPos{true};
    /// Serialize irisPos field.
    bool irisPos{true};
    /// Serialize irisHwPos field.
    bool irisHwPos{true};
    /// Serialize focusMode field.
    bool focusMode{true};
    /// Serialize filterMode field.
    bool filterMode{true};
    /// Serialize afRoiX0 field.
    bool afRoiX0{true};
    /// Serialize afRoiY0 field.
    bool afRoiY0{true};
    /// Serialize afRoiX1 field.
    bool afRoiX1{true};
    /// Serialize afRoiY1 field.
    bool afRoiY1{true};
    /// Serialize zoomSpeed field.
    bool zoomSpeed{true};
    /// Serialize zoomHwSpeed field.
    bool zoomHwSpeed{true};
    /// Serialize zoomHwMaxSpeed field.
    bool zoomHwMaxSpeed{true};
    /// Serialize focusSpeed field.
    bool focusSpeed{true};
    /// Serialize focusHwSpeed field.
    bool focusHwSpeed{true};
    /// Serialize focusHwMaxSpeed field.
    bool focusHwMaxSpeed{true};
    /// Serialize irisSpeed field.
    bool irisSpeed{true};
    /// Serialize irisHwSpeed field.
    bool irisHwSpeed{true};
    /// Serialize irisHwMaxSpeed field.
    bool irisHwMaxSpeed{true};
    /// Serialize zoomHwTeleLimit field.
    bool zoomHwTeleLimit{true};
    /// Serialize zoomHwWideLimit field.
    bool zoomHwWideLimit{true};
    /// Serialize focusHwFarLimit field.
    bool focusHwFarLimit{true};
    /// Serialize focusHwNearLimit field.
    bool focusHwNearLimit{true};
    /// Serialize irisHwOpenLimit field.
    bool irisHwOpenLimit{true};
    /// Serialize irisHwCloseLimit field.
    bool irisHwCloseLimit{true};
    /// Serialize focusFactor field.
    bool focusFactor{true};
    /// Serialize isConnected field.
    bool isConnected{true};
    /// Serialize afHwSpeed field.
    bool afHwSpeed{true};
    /// Serialize focusFactorThreshold field.
    bool focusFactorThreshold{true};
    /// Serialize refocusTimeoutSec field.
    bool refocusTimeoutSec{true};
    /// Serialize afIsActive field.
    bool afIsActive{true};
    /// Serialize irisMode field.
    bool irisMode{true};
    /// Serialize autoAfRoiWidth field.
    bool autoAfRoiWidth{true};
    /// Serialize autoAfRoiHeight field.
    bool autoAfRoiHeight{true};
    /// Serialize autoAfRoiBorder field.
    bool autoAfRoiBorder{true};
    /// Serialize afRoiMode field.
    bool afRoiMode{true};
    /// Serialize extenderMode field.
    bool extenderMode{true};
    /// Serialize stabiliserMode field.
    bool stabiliserMode{true};
    /// Serialize afRange field.
    bool afRange{true};
    /// Serialize xFovDeg field.
    bool xFovDeg{true};
    /// Serialize yFovDeg field.
    bool yFovDeg{true};
    /// Serialize logMode field.
    bool logMode{true};
    /// Serialize temperature field.
    bool temperature{true};
    /// Serialize isOpen field.
    bool isOpen{true};
    /// Serialize type field.
    bool type{true};
    /// Serialize custom1 field.
    bool custom1{true};
    /// Serialize custom2 field.
    bool custom2{true};
    /// Serialize custom3 field.
    bool custom3{true};
};
```



# LensParams class description



## LensParams class declaration

The **LensParams** class holds the values of all parameters of a lens controller. A program opens a lens controller with an object of the class (see the [initLens(...)](#initlens-method) method) and gets the values of all parameters in it (see the [getParams(...)](#getparams-method) method). The class encodes and decodes the parameters (methods **encode(...)** and **decode(...)**), and the macro **JSON_READABLE** of the **ConfigReader** library makes an object readable from a JSON file and writable to it. The class is declared in the **Lens.h** file. It does not check the values of its fields: the lens controller checks them before use. The class is not thread-safe: an object must not be accessed from several threads at the same time without external synchronization. Class declaration:

```cpp
class LensParams
{
public:

    /// Default value of a speed: percent for zoomSpeed, focusSpeed and
    /// irisSpeed, a value of the lens hardware for the other speeds.
    static constexpr int32_t DEFAULT_SPEED{50};

    /// Default hardware limit of the positions tele, far and open.
    static constexpr int32_t DEFAULT_HW_LIMIT{65535};
    /// Default width and height of the automatic autofocus ROI, pixels.
    static constexpr int32_t DEFAULT_AF_ROI_SIZE{150};

    /// Default border of the video frame for the automatic autofocus ROI,
    /// pixels.
    static constexpr int32_t DEFAULT_AF_ROI_BORDER{100};

    /// Initialization string.
    std::string initString{"/dev/ttyUSB0;9600;20"};
    /// Zoom position.
    int32_t zoomPos{0};
    /// Hardware zoom position.
    int32_t zoomHwPos{0};
    /// Focus position.
    int32_t focusPos{0};
    /// Hardware focus position.
    int32_t focusHwPos{0};
    /// Iris position.
    int32_t irisPos{0};
    /// Hardware iris position.
    int32_t irisHwPos{0};
    /// Focus mode.
    int32_t focusMode{0};
    /// Filter mode.
    int32_t filterMode{0};
    /// Autofocus ROI top-left corner horizontal position in pixels.
    int32_t afRoiX0{0};
    /// Autofocus ROI top-left corner vertical position in pixels.
    int32_t afRoiY0{0};
    /// Autofocus ROI bottom-right corner horizontal position in pixels.
    int32_t afRoiX1{0};
    /// Autofocus ROI bottom-right corner vertical position in pixels.
    int32_t afRoiY1{0};
    /// Zoom speed.
    int32_t zoomSpeed{DEFAULT_SPEED};
    /// Zoom hardware speed.
    int32_t zoomHwSpeed{DEFAULT_SPEED};
    /// Maximum zoom hardware speed.
    int32_t zoomHwMaxSpeed{DEFAULT_SPEED};
    /// Focus speed.
    int32_t focusSpeed{DEFAULT_SPEED};
    /// Focus hardware speed.
    int32_t focusHwSpeed{DEFAULT_SPEED};
    /// Maximum focus hardware speed.
    int32_t focusHwMaxSpeed{DEFAULT_SPEED};
    /// Iris speed.
    int32_t irisSpeed{DEFAULT_SPEED};
    /// Iris hardware speed.
    int32_t irisHwSpeed{DEFAULT_SPEED};
    /// Maximum iris hardware speed.
    int32_t irisHwMaxSpeed{DEFAULT_SPEED};
    /// Zoom hardware tele limit.
    int32_t zoomHwTeleLimit{DEFAULT_HW_LIMIT};
    /// Zoom hardware wide limit.
    int32_t zoomHwWideLimit{0};
    /// Focus hardware far limit.
    int32_t focusHwFarLimit{DEFAULT_HW_LIMIT};
    /// Focus hardware near limit.
    int32_t focusHwNearLimit{0};
    /// Iris hardware open limit.
    int32_t irisHwOpenLimit{DEFAULT_HW_LIMIT};
    /// Iris hardware close limit.
    int32_t irisHwCloseLimit{0};
    /// Focus factor if it was calculated.
    float focusFactor{0.0f};
    /// Lens connection status.
    bool isConnected{false};
    /// Focus hardware speed in autofocus mode.
    int32_t afHwSpeed{DEFAULT_SPEED};
    /// Threshold for changes of focus factor to start refocus.
    float focusFactorThreshold{0.0f};
    /// Timeout for automatic refocus in seconds.
    int32_t refocusTimeoutSec{0};
    /// Flag about active autofocus algorithm.
    bool afIsActive{false};
    /// Iris mode.
    int32_t irisMode{0};

    /// ROI width (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically.
    int32_t autoAfRoiWidth{DEFAULT_AF_ROI_SIZE};

    /// ROI height (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically.
    int32_t autoAfRoiHeight{DEFAULT_AF_ROI_SIZE};

    /// Video frame border size (along vertical and horizontal axes).
    int32_t autoAfRoiBorder{DEFAULT_AF_ROI_BORDER};
    /// AF ROI mode (write/read).
    int32_t afRoiMode{0};
    /// Lens extender mode.
    int32_t extenderMode{0};
    /// Lens stabilization mode.
    int32_t stabiliserMode{0};
    /// Autofocus range.
    int32_t afRange{0};
    /// Current horizontal field of view, degrees.
    float xFovDeg{1.0f};
    /// Current vertical field of view, degrees.
    float yFovDeg{1.0f};
    /// Logging mode.
    int32_t logMode{0};
    /// Lens temperature, degree (read only).
    float temperature{0.0f};
    /// Lens controller initialization status.
    bool isOpen{false};
    /// Lens type.
    int32_t type{0};
    /// Lens custom parameter.
    float custom1{0.0f};
    /// Lens custom parameter.
    float custom2{0.0f};
    /// Lens custom parameter.
    float custom3{0.0f};
    /// List of points to calculate field of view.
    std::vector<FovPoint> fovPoints{};

    /// Macro from ConfigReader to make params readable/writable from JSON.
    JSON_READABLE(LensParams, initString, focusMode, filterMode,
                  afRoiX0, afRoiY0, afRoiX1, afRoiY1, zoomHwMaxSpeed,
                  focusHwMaxSpeed, irisHwMaxSpeed, zoomHwTeleLimit,
                  zoomHwWideLimit, focusHwFarLimit, focusHwNearLimit,
                  irisHwOpenLimit, irisHwCloseLimit, afHwSpeed,
                  focusFactorThreshold, refocusTimeoutSec, irisMode,
                  autoAfRoiWidth, autoAfRoiHeight, autoAfRoiBorder,
                  afRoiMode, extenderMode, stabiliserMode, afRange,
                  logMode, type, custom1, custom2, custom3, fovPoints)

    /// Encode (serialize) params.
    [[nodiscard]] bool encode(
            uint8_t* data, int32_t bufferSize, int32_t& size,
            LensParamsMask* mask = nullptr) const;

    /// Decode (deserialize) params encoded by encode(...) method.
    [[nodiscard]] bool decode(uint8_t* data, int32_t dataSize);
};
```

**Table 5** - Fields of the **LensParams** class. The names in capital letters are the parameters of [LensParam](#lensparam-enum) enum: a field has the value which the [getParam(...)](#getparam-method) method returns for the parameter.

| Field                | Type                    | Description                                                  |
| -------------------- | ----------------------- | ------------------------------------------------------------ |
| initString           | std::string             | Initialization string. A lens controller can have its own format of the string, but it is recommended to divide the parts of the string by the symbol ';'. Recommended format for a controller which uses a serial port: "/dev/ttyUSB0;9600;100" ("/dev/ttyUSB0" - name of the serial port, "9600" - baudrate, "100" - timeout of reading from the port). Default value: "/dev/ttyUSB0;9600;20". |
| zoomPos              | int32_t                 | Zoom position. Setting a parameter is equivalent to the command ZOOM_TO_POS. Lens controller should have zoom range from 0 (full wide) to 65535 (full tele) regardless of the hardware value of the zoom position. If the minimum and maximum zoom position limits are set by the user in the lens parameters, the range of the hardware zoom position must be scaled to the user space 0-65535 range. Parameter value: zoom position 0-65535. User should be able to set zoom movement speed via lens parameters. Default value: 0. |
| zoomHwPos            | int32_t                 | Hardware zoom position. Parameter value depends on implementation and lens hardware. Default value: 0. |
| focusPos             | int32_t                 | Focus position. Setting a parameter is equivalent to the command FOCUS_TO_POS. Lens controller should have focus range from 0 (full near) to 65535 (full far) regardless of the hardware value of the focus position. If the minimum and maximum focus position limits are set by the user in the lens parameters, the range of the hardware focus position must be scaled to the 0-65535 user space range. Parameter value: focus position 0-65535. User should be able to set focus movement speed via lens parameters. Default value: 0. |
| focusHwPos           | int32_t                 | Hardware focus position. Parameter value depends on implementation and lens hardware. Default value: 0. |
| irisPos              | int32_t                 | Iris position. Setting a parameter is equivalent to the command IRIS_TO_POS. Lens controller should have iris range from 0 (full close) to 65535 (full open) regardless of the hardware value of the iris position. If the minimum and maximum iris position limits are set by the user in the lens parameters, the range of the hardware iris position must be scaled to the 0-65535 user space range. Parameter value: iris position 0-65535. User should be able to set iris movement speed via lens parameters. Default value: 0. |
| irisHwPos            | int32_t                 | Hardware iris position. Parameter value depends on implementation. Default value: 0. |
| focusMode            | int32_t                 | Focus mode. Parameter value depends on implementation but it is recommended to keep default values: 0 - Manual focus control, 1 - Auto focus control. Default value: 0. |
| filterMode           | int32_t                 | Filter mode. Parameter value depends on implementation but it is recommended to keep default values: 0 - Filter on, 1 - Filter off. Default value: 0. |
| afRoiX0              | int32_t                 | Autofocus ROI top-left corner horizontal position in pixels. Autofocus ROI is rectangle. Default value: 0. |
| afRoiY0              | int32_t                 | Autofocus ROI top-left corner vertical position in pixels. Autofocus ROI is rectangle. Default value: 0. |
| afRoiX1              | int32_t                 | Autofocus ROI bottom-right corner horizontal position in pixels. Autofocus ROI is rectangle. Default value: 0. |
| afRoiY1              | int32_t                 | Autofocus ROI bottom-right corner vertical position in pixels. Autofocus ROI is rectangle. Default value: 0. |
| zoomSpeed            | int32_t                 | Zoom speed. Lens controller should have zoom speed range from 0 to 100% of max hardware zoom speed (parameter ZOOM_HW_MAX_SPEED). If the user sets a new parameter value of the ZOOM_HW_SPEED the parameter ZOOM_SPEED must be updated automatically. Formula for calculating speed: ZOOM_SPEED = ( ZOOM_HW_SPEED / ZOOM_HW_MAX_SPEED) * 100. Default value: 50. |
| zoomHwSpeed          | int32_t                 | Zoom hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= ZOOM_HW_MAX_SPEED parameter. If the user sets a new parameter value of the ZOOM_SPEED parameter the parameter ZOOM_HW_SPEED must be updated automatically. Formula for calculating hardware speed: ZOOM_HW_SPEED = ( ZOOM_SPEED / 100 ) * ZOOM_HW_MAX_SPEED. Default value: 50. |
| zoomHwMaxSpeed       | int32_t                 | Maximum zoom hardware speed. Value depends on implementation. If user sets new ZOOM_HW_MAX_SPEED value the parameter ZOOM_SPEED must be updated automatically. If new value of ZOOM_HW_MAX_SPEED parameter will be less than ZOOM_HW_SPEED the parameter ZOOM_HW_SPEED must be reduced automatically. Default value: 50. |
| focusSpeed           | int32_t                 | Focus speed. Lens controller should have focus speed range from 0 to 100% of max hardware focus speed (parameter FOCUS_HW_MAX_SPEED). If the user sets a new parameter value of the FOCUS_HW_SPEED the parameter FOCUS_SPEED must be updated automatically. Formula for calculating speed: FOCUS_SPEED = ( FOCUS_HW_SPEED / FOCUS_HW_MAX_SPEED) * 100. Default value: 50. |
| focusHwSpeed         | int32_t                 | Focus hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= FOCUS_HW_MAX_SPEED parameter. If the user sets a new parameter value of the FOCUS_SPEED parameter the parameter FOCUS_HW_SPEED must be updated automatically. Formula for calculating hardware speed: FOCUS_HW_SPEED = ( FOCUS_SPEED / 100 ) * FOCUS_HW_MAX_SPEED. Default value: 50. |
| focusHwMaxSpeed      | int32_t                 | Maximum focus hardware speed. Value depends on implementation. If user sets new FOCUS_HW_MAX_SPEED value the parameters FOCUS_SPEED and FOCUS_HW_SPEED must be updated by lens controller automatically. If new value of FOCUS_HW_MAX_SPEED parameter will be less than FOCUS_HW_SPEED the parameter FOCUS_HW_SPEED must be reduced automatically. Default value: 50. |
| irisSpeed            | int32_t                 | Iris speed. Lens controller should have iris speed range from 0 to 100% of max hardware iris speed (parameter IRIS_HW_MAX_SPEED). If the user sets a new parameter value of the IRIS_HW_SPEED the parameter IRIS_SPEED must be updated automatically. Formula for calculating speed: IRIS_SPEED = ( IRIS_HW_SPEED / IRIS_HW_MAX_SPEED) * 100. Default value: 50. |
| irisHwSpeed          | int32_t                 | Iris hardware speed. Value depends on implementation and lens hardware. The value of the parameter must be <= IRIS_HW_MAX_SPEED parameter. If the user sets a new parameter value of the IRIS_SPEED parameter the parameter IRIS_HW_SPEED must be updated automatically. Formula for calculating hardware speed: IRIS_HW_SPEED = ( IRIS_SPEED / 100 ) * IRIS_HW_MAX_SPEED. Default value: 50. |
| irisHwMaxSpeed       | int32_t                 | Maximum iris hardware speed. Value depends on implementation. If user sets new IRIS_HW_MAX_SPEED value the parameters IRIS_SPEED and IRIS_HW_SPEED must be updated automatically. If new value of IRIS_HW_MAX_SPEED parameter will be less than IRIS_HW_SPEED the parameter IRIS_HW_SPEED must be reduced automatically. Default value: 50. |
| zoomHwTeleLimit      | int32_t                 | Zoom hardware tele limit. Value depends on implementation and lens hardware. Lens controller should control zoom position. Lens controller should stop zoom moving if hardware zoom position will be out of limits. Default value: 65535. |
| zoomHwWideLimit      | int32_t                 | Zoom hardware wide limit. Value depends on implementation and lens hardware. Lens controller should control zoom position. Lens controller should stop zoom moving if hardware zoom position will be out of limits. Default value: 0. |
| focusHwFarLimit      | int32_t                 | Focus hardware far limit. Value depends on implementation and lens hardware. Lens controller should control focus position. Lens controller should stop focus moving if hardware focus position will be out of limits. Default value: 65535. |
| focusHwNearLimit     | int32_t                 | Focus hardware near limit. Value depends on implementation and lens hardware. Lens controller should control focus position. Lens controller should stop focus moving if hardware focus position will be out of limits. Default value: 0. |
| irisHwOpenLimit      | int32_t                 | Iris hardware open limit. Value depends on implementation and lens hardware. Lens controller should control iris position. Lens controller should stop iris moving if hardware iris position will be out of limits. Default value: 65535. |
| irisHwCloseLimit     | int32_t                 | Iris hardware close limit. Value depends on implementation and lens hardware. Lens controller should control iris position. Lens controller should stop iris moving if hardware iris position will be out of limits. Default value: 0. |
| focusFactor          | float                   | Focus factor if it was calculated. If not calculated must be -1. Value depends on particular lens controller. Default value: 0.0. |
| isConnected          | bool                    | Lens connection status. Connection status shows if the lens controller has data exchange with lens equipment. For example, if lens has serial port lens controller connects to serial port (opens serial port file in OS) but lens can be not active (no power). In this case connection status shows that lens controller doesn't have data exchange with lens equipment. If lens controller has data exchange with lens equipment the value is TRUE. If lens controller not initialize the connection status always FALSE. Value: false - not connected. true - connected. Default value: false. |
| afHwSpeed            | int32_t                 | Focus hardware speed in autofocus mode. Value depends on implementation and lens hardware. Default value: 50. |
| focusFactorThreshold | float                   | Threshold for changes of focus factor to start refocus. Value: 0% - no check, 100% - changing x2. Default value: 0.0. |
| refocusTimeoutSec    | int32_t                 | Timeout for automatic refocus in seconds. Value: 0 - no automatic refocus, 100000 - maximum value. Default value: 0. |
| afIsActive           | bool                    | Flag about active autofocus algorithm. Value: 0 - autofocus not working, 1 - working. Default value: false. |
| irisMode             | int32_t                 | Iris mode. Value depends on implementation but it is recommended to keep default values: 0 - manual iris control, 1 - auto iris control. Default value: 0. |
| autoAfRoiWidth       | int32_t                 | ROI width (pixels) for autofocus algorithm when lens controller detects ROI position automatically. Value: from 8 to (video frame width - AUTO_AF_ROI_BORDER * 2). Default value: 150. |
| autoAfRoiHeight      | int32_t                 | ROI height (pixels) for autofocus algorithm when lens controller detects ROI position automatically. Value: from 8 to (video frame height - AUTO_AF_ROI_BORDER * 2). Default value: 150. |
| autoAfRoiBorder      | int32_t                 | Video frame border size (along vertical and horizontal axes). Value: border size from 0 to video frame min(video frame width/height) / 2. Default value: 100. |
| afRoiMode            | int32_t                 | AF ROI mode. Value: 0 - Manual position, 1 - Auto position. Default value: 0. |
| extenderMode         | int32_t                 | Lens extender mode. Value depends on implementation but it is recommended to keep default values: 0 - no extender, 1 - x2 extender. Default value: 0. |
| stabiliserMode       | int32_t                 | Lens stabilization mode. Value depends on implementation but it is recommended to keep default values: 0 - no stabilization, 1 - stabilization. Default value: 0. |
| afRange              | int32_t                 | Autofocus range. Value depends on implementation. Default value: 0. |
| xFovDeg              | float                   | Current horizontal field of view, degrees. Field of view is calculated by lens controller according to initial params or by reading directly from lens hardware. Default value: 1.0. |
| yFovDeg              | float                   | Current vertical field of view, degrees. Field of view is calculated by lens controller according to initial params or by reading directly from lens hardware. Default value: 1.0. |
| logMode              | int32_t                 | Logging mode. Values: 0 - Disable, 1 - Only file, 2 - Only terminal, 3 - File and terminal. Default value: 0. |
| temperature          | float                   | Lens temperature, degree. Default value: 0.0.                |
| isOpen               | bool                    | Lens controller initialization status. Open status shows if the lens controller initialized or not but doesn't show if lens controller has communication with lens equipment. For example, if lens has serial port lens controller connects to serial port (opens serial port file in OS) but lens can be not active (no power). In this case open status just shows that lens controller has opened serial port. Values: false - not open (not initialized), true - open (initialized). Default value: false. |
| type                 | int32_t                 | Lens type. Value depends on implementation. Type allows to lens initialize necessary parameters for particular lens hardware. Default value: 0. |
| custom1              | float                   | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. Default value: 0.0. |
| custom2              | float                   | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. Default value: 0.0. |
| custom3              | float                   | Lens custom parameter. Value depends on particular lens controller. Custom parameters used when particular lens equipment has specific unusual parameter. Default value: 0.0. |
| fovPoints            | `std::vector<FovPoint>` | List of points of the field of view ([FovPoint](#fovpoint-class) class). The lens controller calculates the field of view between the points. Default value: empty. |



## Serialize params

The **encode(...)** method serializes the params into a buffer, for example to send them over a communication channel. The mask excludes fields from the data. The fields **initString** and **fovPoints** are never encoded. The method does not change the object. Method declaration:

```cpp
[[nodiscard]] bool encode(
        uint8_t* data, int32_t bufferSize, int32_t& size,
        LensParamsMask* mask = nullptr) const;
```

| Parameter  | Description                                                  |
| ---------- | ------------------------------------------------------------ |
| data       | Pointer to the buffer for the encoded data. Must not be nullptr. The buffer belongs to the caller. The pointer is used only during the call. |
| bufferSize | Size of the buffer, bytes. Must be at least 201 bytes (the size of the data with all fields), also when the mask excludes fields. |
| size       | Output value: size of the encoded data, bytes. It is 0 if the params are not encoded. |
| mask       | Pointer to the [LensParamsMask](#lensparamsmask-struct) structure. If the pointer is nullptr all fields are encoded. The pointer is used only during the call. |

**Returns:** TRUE if the params are encoded or FALSE if not (the pointer to the buffer is nullptr or the buffer is smaller than 201 bytes). If FALSE is returned the buffer is not changed.

**Table 6** - Format of the encoded data. The size of the data is from 10 bytes (no fields) to 201 bytes (all fields).

| Bytes   | Content                                                      |
| ------- | ------------------------------------------------------------ |
| 1       | Data type: **0x02**.                                         |
| 1       | Major version of the format: 4. The version of the format is not the version of the library. |
| 1       | Minor version of the format: 4.                              |
| 7       | Mask of the fields in the order of the [LensParamsMask](#lensparamsmask-struct) structure: bit **0x80** of the first byte - **zoomPos**, bit **0x40** of the first byte - **zoomHwPos** and so on to bit **0x40** of the last byte - **custom3**. The other 6 bits of the last byte are 0. |
| 0 - 191 | Fields whose bit of the mask is 1, in the order of the [LensParamsMask](#lensparamsmask-struct) structure, without gaps. An **int32_t** field: 4 bytes, two's complement value, the least significant byte first. A **float** field: 4 bytes, IEEE 754 single precision value, the least significant byte first. A **bool** field: 1 byte, 0 (false) or 1 (true). |

All fields are encoded. Example:

```cpp
// Prepare params.
constexpr int32_t ZOOM_POS{1000};
rapidpixel::LensParams params{};
params.zoomPos = ZOOM_POS;

// Encode (serialize) all params.
constexpr size_t BUFFER_SIZE{256U};
std::array<uint8_t, BUFFER_SIZE> buffer{};
int32_t size{0};
if (!params.encode(buffer.data(), static_cast<int32_t>(buffer.size()), size))
{
    std::cerr << "Can't encode params" << std::endl;
    return false;
}
std::cout << "Encoded data size: " << size << " bytes" << std::endl;
```

Console output:

```bash
Encoded data size: 201 bytes
```

The mask excludes the fields **xFovDeg** and **yFovDeg**. Example:

```cpp
// Prepare params.
constexpr int32_t ZOOM_POS{1000};
rapidpixel::LensParams params{};
params.zoomPos = ZOOM_POS;

// Prepare the mask: the field of view is not encoded.
rapidpixel::LensParamsMask mask{};
mask.xFovDeg = false;
mask.yFovDeg = false;

// Encode (serialize) params.
constexpr size_t BUFFER_SIZE{256U};
std::array<uint8_t, BUFFER_SIZE> buffer{};
int32_t size{0};
if (!params.encode(buffer.data(), static_cast<int32_t>(buffer.size()), size,
                   &mask))
{
    std::cerr << "Can't encode params" << std::endl;
    return false;
}
std::cout << "Encoded data size: " << size << " bytes" << std::endl;
```

Console output:

```bash
Encoded data size: 193 bytes
```



## Deserialize params

The **decode(...)** method deserializes params which the **encode(...)** method encoded, for example after they are received from a communication channel. The data is not trusted: the method checks the data type, the version, the mask and the size of the data before it reads a field, and it never reads outside of the given size. The method accepts only data with the version of the format of **Table 6**. The library versions 4.4.x write the same version of the format. A field which is not in the data is set to 0 (false for a **bool** field), and the fields **initString** and **fovPoints** are empty after the call. Any byte of a **bool** field which is not 0 is read as true. Bytes after the last field are ignored. The values are not checked against any range: the lens controller checks them before use. Method declaration:

```cpp
[[nodiscard]] bool decode(uint8_t* data, int32_t dataSize);
```

| Parameter | Description                                                  |
| --------- | ------------------------------------------------------------ |
| data      | Pointer to the encoded data. Must not be nullptr. The method does not change the data. The pointer is used only during the call. |
| dataSize  | Size of the encoded data, bytes: the number of bytes which can be read from the pointer. |

**Returns:** TRUE if the params are decoded or FALSE if not (the pointer is nullptr, the size is smaller than 10 bytes, the data type or the version is not the one of **Table 6**, one of the last 6 bits of the mask is not 0, the data ends before the last field of the mask, or there is not enough memory). If FALSE is returned the object is not changed.

Example:

```cpp
// Prepare params.
constexpr int32_t ZOOM_POS{1000};
rapidpixel::LensParams params{};
params.zoomPos = ZOOM_POS;

// Encode (serialize) all params.
constexpr size_t BUFFER_SIZE{256U};
std::array<uint8_t, BUFFER_SIZE> buffer{};
int32_t size{0};
if (!params.encode(buffer.data(), static_cast<int32_t>(buffer.size()), size))
{
    std::cerr << "Can't encode params" << std::endl;
    return false;
}

// Decode (deserialize) params.
rapidpixel::LensParams decodedParams{};
if (!decodedParams.decode(buffer.data(), size))
{
    std::cerr << "Can't decode params" << std::endl;
    return false;
}
std::cout << "Zoom position: " << decodedParams.zoomPos << std::endl;
```

Console output:

```bash
Zoom position: 1000
```



## Read params from JSON file and write to JSON file

The **ConfigReader** library reads the params from a JSON file and writes them to a JSON file. Example:

```cpp
// Write params to the file.
constexpr int32_t TELE_POS{50000};
constexpr float WIDE_FOV{40.0f};
constexpr float TELE_FOV{2.0f};
rapidpixel::LensParams in{};
rapidpixel::FovPoint point{};
point.xFovDeg = WIDE_FOV;
point.yFovDeg = WIDE_FOV;
in.fovPoints.push_back(point);
point.hwZoomPos = TELE_POS;
point.xFovDeg = TELE_FOV;
point.yFovDeg = TELE_FOV;
in.fovPoints.push_back(point);
rapidpixel::ConfigReader inConfig{};
if (!inConfig.set(in, "lensParams"))
{
    std::cerr << "Can't copy params to the config reader" << std::endl;
    return false;
}
if (!inConfig.writeToFile("TestLensParams.json"))
{
    std::cerr << "Can't write params to the file" << std::endl;
    return false;
}

// Read params from the file.
rapidpixel::ConfigReader outConfig{};
rapidpixel::LensParams out{};
if (!outConfig.readFromFile("TestLensParams.json"))
{
    std::cerr << "Can't read the file" << std::endl;
    return false;
}
if (!outConfig.get(out, "lensParams"))
{
    std::cerr << "Can't read params from the document" << std::endl;
    return false;
}
std::cout << "Points: " << out.fovPoints.size() << std::endl;
```

Console output:

```bash
Points: 2
```

The file **TestLensParams.json** of the example:

```json
{
    "lensParams": {
        "initString": "/dev/ttyUSB0;9600;20",
        "focusMode": 0,
        "filterMode": 0,
        "afRoiX0": 0,
        "afRoiY0": 0,
        "afRoiX1": 0,
        "afRoiY1": 0,
        "zoomHwMaxSpeed": 50,
        "focusHwMaxSpeed": 50,
        "irisHwMaxSpeed": 50,
        "zoomHwTeleLimit": 65535,
        "zoomHwWideLimit": 0,
        "focusHwFarLimit": 65535,
        "focusHwNearLimit": 0,
        "irisHwOpenLimit": 65535,
        "irisHwCloseLimit": 0,
        "afHwSpeed": 50,
        "focusFactorThreshold": 0.0,
        "refocusTimeoutSec": 0,
        "irisMode": 0,
        "autoAfRoiWidth": 150,
        "autoAfRoiHeight": 150,
        "autoAfRoiBorder": 100,
        "afRoiMode": 0,
        "extenderMode": 0,
        "stabiliserMode": 0,
        "afRange": 0,
        "logMode": 0,
        "type": 0,
        "custom1": 0.0,
        "custom2": 0.0,
        "custom3": 0.0,
        "fovPoints": [
            {
                "hwZoomPos": 0,
                "xFovDeg": 40.0,
                "yFovDeg": 40.0
            },
            {
                "hwZoomPos": 50000,
                "xFovDeg": 2.0,
                "yFovDeg": 2.0
            }
        ]
    }
}
```

All fields of the **JSON_READABLE** macro are required. The **get(...)** method of **ConfigReader** returns FALSE and does not change the params object if the section is not in the document, if a field is not in the section or if a value can't be converted to the type of the field. A field of the section which the class does not have is ignored. The values are not checked against any range: the lens controller checks them before use. The fields which show the state of the lens are not in the file: **zoomPos**, **zoomHwPos**, **focusPos**, **focusHwPos**, **irisPos**, **irisHwPos**, **zoomSpeed**, **zoomHwSpeed**, **focusSpeed**, **focusHwSpeed**, **irisSpeed**, **irisHwSpeed**, **focusFactor**, **isConnected**, **afIsActive**, **xFovDeg**, **yFovDeg**, **temperature** and **isOpen**.



# Build and connect to your project



## Build stand alone

The repository has no sub-repositories. The libraries which **Lens** depends on (**Frame** and **ConfigReader**) are placed in the same folder as **Lens**: copy their folders, for example from the folder **modules** of the RapidPixel SDK. The structure of the folder:

```bash
<work folder>
    Lens
    Frame
    ConfigReader
```

The commands to build the library, the test application and the example:

```bash
cd Lens
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

The applications **LensDataStructuresTest** and **LensExample** are in the folder **bin** of the build folder (in the folder **bin/Release** with the Visual Studio generator). When **Lens** is the top-level CMake project, its main **CMakeLists.txt** file adds the folders **../Frame** and **../ConfigReader** before the library. If a folder does not exist, CMake stops with an error.



## CMake options

**Table 7** - CMake options of the repository. **${PARENT}** is the prefix which the top-level project sets (empty if **Lens** is the top-level project).

| Option                              | Default                                           | Description                                                  |
| ----------------------------------- | ------------------------------------------------- | ------------------------------------------------------------ |
| ${PARENT}_LENS                      | ON                                                | Build the library.                                           |
| ${PARENT}_LENS_TEST                 | ON (stand alone), OFF (included in other project) | Build the test application.                                  |
| ${PARENT}_LENS_EXAMPLE              | ON (stand alone), OFF (included in other project) | Build the example.                                           |
| ${PARENT}_LENS_FUZZ                 | OFF                                               | Build the fuzz targets of the **LensParams::decode(...)** and **Lens::decodeCommand(...)** methods. With another compiler than Clang on Linux CMake stops with an error. The option is set on the command line. |
| ${PARENT}_SUBMODULE_CACHE_OVERWRITE | ON                                                | Forced rewriting of the options above, except the option of the fuzz targets, in the CMake cache. The top-level project sets it to OFF when it includes **Lens**. |
| CMAKE_BUILD_TYPE                    | Release (if not specified)                        | Build type.                                                  |



## Connect to your project

The library is connected to a CMake project as source code. For example, your repository has the structure:

```bash
CMakeLists.txt
src
    CMakeLists.txt
    yourLib.h
    yourLib.cpp
```

Create the folder **3rdparty** in your repository and copy the folders of the libraries **Frame**, **ConfigReader** and **Lens** there (for example from the folder **modules** of the RapidPixel SDK). The structure of your repository with the libraries:

```bash
CMakeLists.txt
src
    CMakeLists.txt
    yourLib.h
    yourLib.cpp
3rdparty
    Frame
    ConfigReader
    Lens
```

When **Lens** is included in another project it does not add the libraries it depends on: your project adds **Frame** and **ConfigReader** by itself. If a library is not added, the build stops with the message of the compiler that the file **Frame.h** or **ConfigReader.h** is not found. Create the file **CMakeLists.txt** in the folder **3rdparty**:

```cmake
cmake_minimum_required(VERSION 3.13)

################################################################################
## 3RD-PARTY
## dependencies for the project
################################################################################
project(3rdparty LANGUAGES CXX)

################################################################################
## SETTINGS
## basic 3rd-party settings before use
################################################################################
# To inherit the top-level architecture when the project is used as a submodule.
SET(PARENT ${PARENT}_YOUR_PROJECT_3RDPARTY)
# Disable self-overwriting of parameters inside included subdirectories.
SET(${PARENT}_SUBMODULE_CACHE_OVERWRITE OFF CACHE BOOL "" FORCE)

################################################################################
## CONFIGURATION
## 3rd-party submodules configuration
################################################################################
SET(${PARENT}_SUBMODULE_FRAME                           ON  CACHE BOOL "" FORCE)
if (${PARENT}_SUBMODULE_FRAME)
    SET(${PARENT}_FRAME                                 ON  CACHE BOOL "" FORCE)
    SET(${PARENT}_FRAME_TEST                            OFF CACHE BOOL "" FORCE)
    SET(${PARENT}_FRAME_EXAMPLE                         OFF CACHE BOOL "" FORCE)
endif()

SET(${PARENT}_SUBMODULE_CONFIG_READER                   ON  CACHE BOOL "" FORCE)
if (${PARENT}_SUBMODULE_CONFIG_READER)
    SET(${PARENT}_CONFIG_READER                         ON  CACHE BOOL "" FORCE)
    SET(${PARENT}_CONFIG_READER_EXAMPLES                OFF CACHE BOOL "" FORCE)
    SET(${PARENT}_CONFIG_READER_TESTS                   OFF CACHE BOOL "" FORCE)
endif()

SET(${PARENT}_SUBMODULE_LENS                            ON  CACHE BOOL "" FORCE)
if (${PARENT}_SUBMODULE_LENS)
    SET(${PARENT}_LENS                                  ON  CACHE BOOL "" FORCE)
    SET(${PARENT}_LENS_TEST                             OFF CACHE BOOL "" FORCE)
    SET(${PARENT}_LENS_EXAMPLE                          OFF CACHE BOOL "" FORCE)
endif()

################################################################################
## INCLUDING SUBDIRECTORIES
## Adding subdirectories according to the 3rd-party configuration
################################################################################
if (${PARENT}_SUBMODULE_FRAME)
    add_subdirectory(Frame)
endif()

if (${PARENT}_SUBMODULE_CONFIG_READER)
    add_subdirectory(ConfigReader)
endif()

if (${PARENT}_SUBMODULE_LENS)
    add_subdirectory(Lens)
endif()
```

The file **3rdparty/CMakeLists.txt** adds the folders **Frame**, **ConfigReader** and **Lens** to your project (in this order: **Lens** is added after the libraries it depends on) and switches the test application and the example off. The structure of your repository:

```bash
CMakeLists.txt
src
    CMakeLists.txt
    yourLib.h
    yourLib.cpp
3rdparty
    CMakeLists.txt
    Frame
    ConfigReader
    Lens
```

Add the folder **3rdparty** at the end of the main **CMakeLists.txt** file of your repository:

```cmake
add_subdirectory(3rdparty)
```

Link the library in the file **src/CMakeLists.txt** of your repository:

```cmake
target_link_libraries(${PROJECT_NAME} Lens)
```



# Portability

The encoded commands and the encoded params have the same bytes on every computer: they do not depend on the byte order of the processor. The library has no code for particular instruction sets.



# How to make custom implementation

A lens controller is a class which inherits the **Lens** class. It defines all virtual methods of the interface. The folder **example** has a lens controller without lens hardware: it keeps the parameters, checks the values which come from outside and shows where the code for the lens hardware is placed. The rules for a lens controller:

1. The methods can be called from several threads at the same time. The example protects its parameters with a mutex.
2. The values of **setParam(...)**, **initLens(...)**, **executeCommand(...)** and **decodeAndExecuteCommand(...)** come from outside: the lens controller checks them and returns FALSE for a value which is not valid. The value of a parameter can be NaN or infinity.
3. The **decodeAndExecuteCommand(...)** method uses the static method [decodeCommand(...)](#decodecommand-method) and calls **executeCommand(...)** or **setParam(...)**.
4. The **getParams(...)** method returns the values which **getParam(...)** returns.
5. A command, a parameter or a video frame which the lens controller does not support changes nothing.

Declaration of the class of the example (file **example/CustomLens.h**):

```cpp
class CustomLens : public Lens
{
public:

    /// Constructor.
    CustomLens() = default;

    /// Destructor.
    ~CustomLens() override = default;

    /// The copy constructor is deleted: the object owns a mutex.
    CustomLens(const CustomLens&) = delete;

    /// The move constructor is deleted: the object owns a mutex.
    CustomLens(CustomLens&&) = delete;

    /// The copy assignment operator is deleted: the object owns a mutex.
    CustomLens& operator=(const CustomLens&) = delete;

    /// The move assignment operator is deleted: the object owns a mutex.
    CustomLens& operator=(CustomLens&&) = delete;

    /// Get the version of the lens controller.
    [[nodiscard]] static std::string getVersion();

    /// Open the lens controller.
    [[nodiscard]] bool openLens(std::string initString) override;

    /// Open the lens controller with a set of params.
    [[nodiscard]] bool initLens(LensParams& params) override;

    /// Close the lens controller.
    void closeLens() override;

    /// Get the open status of the lens controller.
    [[nodiscard]] bool isLensOpen() override;

    /// Get the connection status.
    [[nodiscard]] bool isLensConnected() override;

    /// Set the value of a param.
    [[nodiscard]] bool setParam(LensParam id, float value) override;

    /// Get the value of a param.
    [[nodiscard]] float getParam(LensParam id) override;

    /// Get all params.
    void getParams(LensParams& params) override;

    /// Execute a command.
    [[nodiscard]] bool executeCommand(
            LensCommand id, float arg = 0.0f) override;

    /// Add a video frame for the autofocus.
    void addVideoFrame(Frame& frame) override;

    /// Decode a command and execute it.
    [[nodiscard]] bool decodeAndExecuteCommand(
            uint8_t* data, int32_t size) override;
};
```



# Example

The example opens the lens controller **CustomLens** and controls it with the methods of the **Lens** class: it sets a parameter and executes a command, and then it does the same with encoded data as a program on another computer does. The file **example/main.cpp**:

```cpp
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <memory>
#include "CustomLens.h"
#include "Lens.h"



namespace
{
/// Size of an encoded command, bytes.
constexpr size_t COMMAND_SIZE{11U};
/// Size of the buffer for the encoded params, bytes.
constexpr size_t BUFFER_SIZE{256U};
/// Zoom speed in the example, percent.
constexpr float ZOOM_SPEED{75.0f};
/// Value outside of the valid range of the zoom speed.
constexpr float NOT_VALID_SPEED{101.0f};
/// Zoom position in the example.
constexpr float ZOOM_POS{30000.0f};
/// Focus position in the example.
constexpr float FOCUS_POS{1000.0f};



/// Control the lens in the same program. Returns true if all calls succeeded.
[[nodiscard]] bool controlLens(rapidpixel::Lens& lens)
{
    // Set a param. Every call that can fail is checked.
    using rapidpixel::LensParam;
    if (!lens.setParam(LensParam::ZOOM_SPEED, ZOOM_SPEED))
    {
        std::cerr << "Can't set zoom speed" << std::endl;
        return false;
    }

    // A value outside of the valid range is rejected.
    if (lens.setParam(LensParam::ZOOM_SPEED, NOT_VALID_SPEED))
    {
        std::cerr << "Not valid value was accepted" << std::endl;
        return false;
    }
    std::cout << "Zoom speed: " << lens.getParam(LensParam::ZOOM_SPEED)
              << std::endl;

    // Execute a command with an argument.
    using rapidpixel::LensCommand;
    if (!lens.executeCommand(LensCommand::ZOOM_TO_POS, ZOOM_POS))
    {
        std::cerr << "Can't move zoom" << std::endl;
        return false;
    }
    std::cout << "Zoom position: " << lens.getParam(LensParam::ZOOM_POS)
              << std::endl;

    return true;
}



/// Control the lens from another computer: a command and the params are sent
/// as data. Returns true if all calls succeeded.
[[nodiscard]] bool controlRemoteLens(rapidpixel::Lens& lens)
{
    // The control program encodes a command.
    std::array<uint8_t, COMMAND_SIZE> command{};
    int32_t commandSize{0};
    rapidpixel::Lens::encodeCommand(
            command.data(),
            commandSize,
            rapidpixel::LensCommand::FOCUS_TO_POS,
            FOCUS_POS);

    // The program with the lens controller decodes and executes it.
    if (!lens.decodeAndExecuteCommand(command.data(), commandSize))
    {
        std::cerr << "Can't execute command" << std::endl;
        return false;
    }

    // It sends the params back. Only the selected fields are encoded: here
    // all fields except the field of view.
    rapidpixel::LensParams params{};
    lens.getParams(params);
    rapidpixel::LensParamsMask mask{};
    mask.xFovDeg = false;
    mask.yFovDeg = false;
    std::array<uint8_t, BUFFER_SIZE> buffer{};
    int32_t size{0};
    if (!params.encode(buffer.data(), static_cast<int32_t>(buffer.size()),
                       size, &mask))
    {
        std::cerr << "Can't encode params" << std::endl;
        return false;
    }
    std::cout << "Encoded params size: " << size << " bytes" << std::endl;

    // The control program decodes the params.
    rapidpixel::LensParams receivedParams{};
    if (!receivedParams.decode(buffer.data(), size))
    {
        std::cerr << "Can't decode params" << std::endl;
        return false;
    }
    std::cout << "Focus position: " << receivedParams.focusPos << std::endl;

    return true;
}



/// Run the example. Returns true if all calls of the library succeeded.
[[nodiscard]] bool runExample()
{
    std::cout << "Lens v" << rapidpixel::Lens::getVersion() << std::endl;
    std::cout << "CustomLens v" << rapidpixel::CustomLens::getVersion()
              << std::endl;

    // A program uses every lens controller through the interface class: only
    // this line depends on the lens.
    const std::unique_ptr<rapidpixel::Lens> lens{
        std::make_unique<rapidpixel::CustomLens>()};
    if (!lens->openLens("/dev/ttyUSB0;9600;100"))
    {
        std::cerr << "Can't open lens controller" << std::endl;
        return false;
    }

    bool result{controlLens(*lens)};
    if (result)
    {
        result = controlRemoteLens(*lens);
    }
    lens->closeLens();

    return result;
}



/// Run the application and report an exception. Returns true if the example
/// finished without an error.
[[nodiscard]] bool run()
{
    bool result{false};
    try
    {
        result = runExample();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Exception: " << error.what() << std::endl;
    }
    return result;
}
}



int main()
{
    // No exception leaves main(): an error is reported by the exit code.
    try
    {
        return run() ? 0 : 1;
    }
    catch (...)
    {
        return 1;
    }
}
```

Console output:

```bash
Lens v4.5.0
CustomLens v1.0.1
Zoom speed: 75
Zoom position: 30000
Encoded params size: 193 bytes
Focus position: 1000
```
