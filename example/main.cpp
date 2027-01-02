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
