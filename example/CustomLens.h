#ifndef RAPIDPIXEL_CUSTOMLENS_H
#define RAPIDPIXEL_CUSTOMLENS_H
#include <cstdint>
#include <mutex>
#include <string>
#include "Frame.h"
#include "Lens.h"



namespace rapidpixel
{
/**
 * @brief Example of a lens controller: it keeps the params, checks the values
 * which come from outside and does not control any lens hardware.
 *
 * An object cannot be copied or moved: it owns a mutex.
 *
 * @note All methods are thread-safe. A method waits only while another thread
 * executes a method of the same object.
 */
class CustomLens : public Lens
{
public:

    /**
     * @brief Constructor: the lens controller is not open and has the default
     * params.
     */
    CustomLens() = default;

    /**
     * @brief Destructor.
     */
    ~CustomLens() override = default;

    /**
     * @brief The copy constructor is deleted: the object owns a mutex.
     */
    CustomLens(const CustomLens&) = delete;

    /**
     * @brief The move constructor is deleted: the object owns a mutex.
     */
    CustomLens(CustomLens&&) = delete;

    /**
     * @brief The copy assignment operator is deleted: the object owns a mutex.
     */
    CustomLens& operator=(const CustomLens&) = delete;

    /**
     * @brief The move assignment operator is deleted: the object owns a mutex.
     */
    CustomLens& operator=(CustomLens&&) = delete;

    /**
     * @brief Get the version of the lens controller.
     * @return String of the version: "Major.Minor.Patch".
     * @note Deviation PERMIT-08: every library returns its own version with a
     * method of this name, so the method hides the method of the interface.
     */
    [[nodiscard]] static std::string getVersion();

    /**
     * @brief Open the lens controller.
     *
     * The method is used instead of initLens(...).
     *
     * @param initString Init string of at most 256 bytes. The example keeps it
     * in the params and does not use it.
     * @return TRUE if the lens controller is open or FALSE if not (the init
     * string is too long). If FALSE is returned the lens controller is not
     * changed.
     */
    [[nodiscard]] bool openLens(std::string initString) override;

    /**
     * @brief Open the lens controller with a set of params.
     *
     * The method is used instead of openLens(...).
     *
     * @param params Params of the lens controller. The valid values are:
     * positions from 0 to 65535, speeds from 0 to 100, modes 0 and 1 (logMode
     * from 0 to 3), refocusTimeoutSec from 0 to 100000, coordinates and border
     * of the autofocus ROI not below 0, size of the automatic autofocus ROI
     * not below 8, focusFactorThreshold from 0 to 100, finite values of the
     * custom params, at most 256 bytes of initString and at most 256
     * fovPoints. The other fields can have any value.
     * @return TRUE if the lens controller is open or FALSE if not (a value is
     * not valid). If FALSE is returned the lens controller is not changed.
     */
    [[nodiscard]] bool initLens(LensParams& params) override;

    /**
     * @brief Close the lens controller.
     */
    void closeLens() override;

    /**
     * @brief Get the open status of the lens controller.
     * @return TRUE if the lens controller is open or FALSE if not.
     */
    [[nodiscard]] bool isLensOpen() override;

    /**
     * @brief Get the connection status.
     *
     * The example has no lens hardware: an open lens controller is connected.
     *
     * @return TRUE if the lens controller is connected or FALSE if not.
     */
    [[nodiscard]] bool isLensConnected() override;

    /**
     * @brief Set the value of a param.
     * @param id ID of the param.
     * @param value Value of the param. The value of an integer param is
     * rounded towards zero. The valid values are described in initLens(...).
     * @return TRUE if the param is set or FALSE if not (the param is read only
     * or unknown, or the value is not valid). If FALSE is returned the param
     * is not changed.
     */
    [[nodiscard]] bool setParam(LensParam id, float value) override;

    /**
     * @brief Get the value of a param.
     * @param id ID of the param.
     * @return Value of the param or -1 if the param does not exist.
     */
    [[nodiscard]] float getParam(LensParam id) override;

    /**
     * @brief Get all params.
     * @param params Output params object.
     */
    void getParams(LensParams& params) override;

    /**
     * @brief Execute a command.
     *
     * The example moves nothing: a command which moves to a position sets the
     * position, AF_START and AF_STOP set and reset the flag of the active
     * autofocus, and the other commands change nothing.
     *
     * @param id ID of the command.
     * @param arg Argument of the command. The argument of ZOOM_TO_POS,
     * FOCUS_TO_POS and IRIS_TO_POS is a position from 0 to 65535. The other
     * commands ignore the argument.
     * @return TRUE if the command is executed or FALSE if not (the command is
     * unknown or the argument is not valid).
     */
    [[nodiscard]] bool executeCommand(
            LensCommand id, float arg = 0.0f) override;

    /**
     * @brief Add a video frame for the autofocus.
     *
     * The example has no autofocus: the frame is ignored.
     *
     * @param frame Video frame.
     */
    void addVideoFrame(Frame& frame) override;

    /**
     * @brief Decode a command and execute it.
     * @param data Pointer to the encoded command of size bytes. Must not be
     * nullptr. The pointer is used only during the call.
     * @param size Size of the encoded command, bytes.
     * @return TRUE if the command is decoded and executed or FALSE if not (see
     * Lens::decodeCommand(...), setParam(...) and executeCommand(...)).
     */
    [[nodiscard]] bool decodeAndExecuteCommand(
            uint8_t* data, int32_t size) override;

private:

    /// Params of the lens controller. Protected by m_paramsMutex.
    LensParams m_params{};
    /// Mutex to protect m_params.
    std::mutex m_paramsMutex{};
};
}

#endif
