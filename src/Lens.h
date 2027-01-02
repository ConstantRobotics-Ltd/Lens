#ifndef RAPIDPIXEL_LENS_H
#define RAPIDPIXEL_LENS_H
#include <cstdint>
#include <string>
#include <vector>
#include "ConfigReader.h"
#include "Frame.h"



namespace rapidpixel
{
/**
 * @brief Point of the table of the field of view: the field of view which the
 * lens has at one hardware position of the zoom.
 *
 * @note The class is not thread-safe: an object must not be accessed from
 * several threads at the same time without external synchronization. The
 * methods do not wait.
 */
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



/**
 * @brief Mask of the lens params for encoding (serializing).
 *
 * Each flag enables serialization of the LensParams field with the same name
 * (see LensParams::encode(...)).
 */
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



/**
 * @brief Params of a lens controller.
 *
 * The class does not check the values of its fields: the lens controller must
 * validate them before use. An object can be copied and moved.
 *
 * @note The class is not thread-safe: an object must not be accessed from
 * several threads at the same time without external synchronization. The
 * methods do not wait.
 */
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

    /// Initialization string. A lens controller can have its own format of the
    /// string, but it is recommended to divide the parts of the string by the
    /// symbol ';'. Recommended format for a controller which uses a serial
    /// port: "/dev/ttyUSB0;9600;100" ("/dev/ttyUSB0" - name of the serial
    /// port, "9600" - baudrate, "100" - timeout of reading from the port).
    std::string initString{"/dev/ttyUSB0;9600;20"};

    /// Zoom position. Setting a parameter is equivalent to the command
    /// ZOOM_TO_POS. Lens controller should have zoom range from 0 (full wide)
    /// to 65535 (full tele) regardless of the hardware value of the zoom
    /// position. If the minimum and maximum zoom position limits are set by
    /// the user in the lens parameters, the range of the hardware zoom position
    /// must be scaled to the user space 0-65535 range. Parameter value: zoom
    /// position 0-65535. User should be able to set zoom movement speed via
    /// lens parameters.
    int32_t zoomPos{0};

    /// Hardware zoom position. Parameter value depends on implementation and
    /// lens hardware.
    int32_t zoomHwPos{0};

    /// Focus position. Setting a parameter is equivalent to the command
    /// FOCUS_TO_POS. Lens controller should have focus range from 0 (full near)
    /// to 65535 (full far) regardless of the hardware value of the focus
    /// position. If the minimum and maximum focus position limits are set by
    /// the user in the lens parameters, the range of the hardware focus
    /// position must be scaled to the 0-65535 user space range. Parameter
    /// value: focus position 0-65535. User should be able to set focus movement
    /// speed via lens parameters.
    int32_t focusPos{0};

    /// Hardware focus position. Parameter value depends on implementation and
    /// lens hardware.
    int32_t focusHwPos{0};

    /// Iris position. Setting a parameter is equivalent to the command
    /// IRIS_TO_POS. Lens controller should have iris range from 0 (full close)
    /// to 65535 (full open) regardless of the hardware value of the iris
    /// position. If the minimum and maximum iris position limits are set by the
    /// user in the lens parameters, the range of the hardware iris position
    /// must be scaled to the 0-65535 user space range. Parameter value: iris
    /// position 0-65535. User should be able to set iris movement speed via
    /// lens parameters.
    int32_t irisPos{0};

    /// Hardware iris position. Parameter value depends on implementation.
    int32_t irisHwPos{0};

    /// Focus mode. Parameter value depends on implementation but it is
    /// recommended to keep default values: 0 - Manual focus control,
    /// 1 - Auto focus control.
    int32_t focusMode{0};

    /// Filter mode. Parameter value depends on implementation but it is
    /// recommended to keep default values: 0 - Filter on, 1 - Filter off.
    int32_t filterMode{0};

    /// Autofocus ROI top-left corner horizontal position in pixels.
    /// Autofocus ROI is rectangle.
    int32_t afRoiX0{0};

    /// Autofocus ROI top-left corner vertical position in pixels.
    /// Autofocus ROI is rectangle.
    int32_t afRoiY0{0};

    /// Autofocus ROI bottom-right corner horizontal position in pixels.
    /// Autofocus ROI is rectangle.
    int32_t afRoiX1{0};

    /// Autofocus ROI bottom-right corner vertical position in pixels.
    /// Autofocus ROI is rectangle.
    int32_t afRoiY1{0};

    /// Zoom speed. Lens controller should have zoom speed range from 0 to
    /// 100% of max hardware zoom speed (parameter ZOOM_HW_MAX_SPEED). If the
    /// user sets a new parameter value of the ZOOM_HW_SPEED the parameter
    /// ZOOM_SPEED must be updated automatically. Formula for calculating speed:
    /// ZOOM_SPEED = ( ZOOM_HW_SPEED / ZOOM_HW_MAX_SPEED) * 100.
    int32_t zoomSpeed{DEFAULT_SPEED};

    /// Zoom hardware speed. Value depends on implementation and lens hardware.
    /// The value of the parameter must be <= ZOOM_HW_MAX_SPEED parameter.
    /// If the user sets a new parameter value of the ZOOM_SPEED parameter
    /// the parameter ZOOM_HW_SPEED must be updated automatically. Formula for
    /// calculating hardware speed:
    /// ZOOM_HW_SPEED = ( ZOOM_SPEED / 100 ) * ZOOM_HW_MAX_SPEED.
    int32_t zoomHwSpeed{DEFAULT_SPEED};

    /// Maximum zoom hardware speed. Value depends on implementation. If user
    /// sets new ZOOM_HW_MAX_SPEED value the parameter ZOOM_SPEED must be
    /// updated automatically. If new value of ZOOM_HW_MAX_SPEED parameter will
    /// be less than ZOOM_HW_SPEED the parameter ZOOM_HW_SPEED must be reduced
    /// automatically.
    int32_t zoomHwMaxSpeed{DEFAULT_SPEED};

    /// Focus speed. Lens controller should have focus speed range from 0 to
    /// 100% of max hardware focus speed (parameter FOCUS_HW_MAX_SPEED). If the
    /// user sets a new parameter value of the FOCUS_HW_SPEED the parameter
    /// FOCUS_SPEED must be updated automatically. Formula for calculating
    /// speed: FOCUS_SPEED = ( FOCUS_HW_SPEED / FOCUS_HW_MAX_SPEED) * 100.
    int32_t focusSpeed{DEFAULT_SPEED};

    /// Focus hardware speed. Value depends on implementation and lens
    /// hardware. The value of the parameter must be <= FOCUS_HW_MAX_SPEED
    /// parameter. If the user sets a new parameter value of the FOCUS_SPEED
    /// parameter the parameter FOCUS_HW_SPEED must be updated automatically.
    /// Formula for calculating hardware speed:
    /// FOCUS_HW_SPEED = ( FOCUS_SPEED / 100 ) * FOCUS_HW_MAX_SPEED.
    int32_t focusHwSpeed{DEFAULT_SPEED};

    /// Maximum focus hardware speed. Value depends on implementation. If user
    /// sets new FOCUS_HW_MAX_SPEED value the parameters FOCUS_SPEED and
    /// FOCUS_HW_SPEED must be updated by lens controller automatically.
    /// If new value of FOCUS_HW_MAX_SPEED parameter will be less than
    /// FOCUS_HW_SPEED the parameter FOCUS_HW_SPEED must be reduced
    /// automatically.
    int32_t focusHwMaxSpeed{DEFAULT_SPEED};

    /// Iris speed. Lens controller should have iris speed range from 0 to 100%
    /// of max hardware iris speed (parameter IRIS_HW_MAX_SPEED). If the user
    /// sets a new parameter value of the IRIS_HW_SPEED the parameter IRIS_SPEED
    /// must be updated automatically. Formula for calculating speed:
    /// IRIS_SPEED = ( IRIS_HW_SPEED / IRIS_HW_MAX_SPEED) * 100.
    int32_t irisSpeed{DEFAULT_SPEED};

    /// Iris hardware speed. Value depends on implementation and lens hardware.
    /// The value of the parameter must be <= IRIS_HW_MAX_SPEED parameter.
    /// If the user sets a new parameter value of the IRIS_SPEED parameter the
    /// parameter IRIS_HW_SPEED must be updated automatically. Formula for
    /// calculating hardware speed:
    /// IRIS_HW_SPEED = ( IRIS_SPEED / 100 ) * IRIS_HW_MAX_SPEED.
    int32_t irisHwSpeed{DEFAULT_SPEED};

    /// Maximum iris hardware speed. Value depends on implementation. If user
    /// sets new IRIS_HW_MAX_SPEED value the parameters IRIS_SPEED and
    /// IRIS_HW_SPEED must be updated automatically. If new value of
    /// IRIS_HW_MAX_SPEED parameter will be less than IRIS_HW_SPEED the
    /// parameter IRIS_HW_SPEED must be reduced automatically.
    int32_t irisHwMaxSpeed{DEFAULT_SPEED};

    /// Zoom hardware tele limit. Value depends on implementation and lens
    /// hardware. Lens controller should control zoom position. Lens controller
    /// should stop zoom moving if hardware zoom position will be out of limits.
    int32_t zoomHwTeleLimit{DEFAULT_HW_LIMIT};

    /// Zoom hardware wide limit. Value depends on implementation and lens
    /// hardware. Lens controller should control zoom position. Lens controller
    /// should stop zoom moving if hardware zoom position will be out of limits.
    int32_t zoomHwWideLimit{0};

    /// Focus hardware far limit. Value depends on implementation and lens
    /// hardware. Lens controller should control focus position. Lens controller
    /// should stop focus moving if hardware focus position will be out of
    /// limits.
    int32_t focusHwFarLimit{DEFAULT_HW_LIMIT};

    /// Focus hardware near limit. Value depends on implementation and lens
    /// hardware. Lens controller should control focus position. Lens controller
    /// should stop focus moving if hardware focus position will be out of
    /// limits.
    int32_t focusHwNearLimit{0};

    /// Iris hardware open limit. Value depends on implementation and lens
    /// hardware. Lens controller should control iris position. Lens controller
    /// should stop iris moving if hardware iris position will be out of limits.
    int32_t irisHwOpenLimit{DEFAULT_HW_LIMIT};

    /// Iris hardware close limit. Value depends on implementation and lens
    /// hardware. Lens controller should control iris position. Lens controller
    /// should stop iris moving if hardware iris position will be out of limits.
    int32_t irisHwCloseLimit{0};

    /// Focus factor if it was calculated. If not calculated must be -1.
    /// Value depends on particular lens controller.
    float focusFactor{0.0f};

    /// Lens connection status. Connection status shows if the lens controller
    /// has data exchange with lens equipment. For example, if lens has serial
    /// port lens controller connects to serial port (opens serial port file
    /// in OS) but lens can be not active (no power). In this case connection
    /// status shows that lens controller doesn't have data exchange with lens
    /// equipment. If lens controller has data exchange with lens equipment
    /// the value is TRUE. If lens controller not initialize the connection
    /// status always FALSE. Value: false - not connected. true - connected.
    bool isConnected{false};

    /// Focus hardware speed in autofocus mode. Value depends on implementation
    /// and lens hardware.
    int32_t afHwSpeed{DEFAULT_SPEED};

    /// Threshold for changes of focus factor to start refocus. Value:
    /// 0% - no check, 100% - changing x2.
    float focusFactorThreshold{0.0f};

    /// Timeout for automatic refocus in seconds. Value:
    /// 0 - no automatic refocus, 100000 - maximum value.
    int32_t refocusTimeoutSec{0};

    /// Flag about active autofocus algorithm. Value: 0 - autofocus not working,
    /// 1 - working.
    bool afIsActive{false};

    /// Iris mode. Value depends on implementation but it is recommended to keep
    /// default values: 0 - manual iris control, 1 - auto iris control.
    int32_t irisMode{0};

    /// ROI width (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically. Value: from 8 to (video frame width -
    /// AUTO_AF_ROI_BORDER * 2).
    int32_t autoAfRoiWidth{DEFAULT_AF_ROI_SIZE};

    /// ROI height (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically. Value: from 8 to (video frame height -
    /// AUTO_AF_ROI_BORDER * 2).
    int32_t autoAfRoiHeight{DEFAULT_AF_ROI_SIZE};

    /// Video frame border size (along vertical and horizontal axes).
    /// Value: border size from 0 to video
    /// frame min(video frame width/height) / 2.
    int32_t autoAfRoiBorder{DEFAULT_AF_ROI_BORDER};

    /// AF ROI mode (write/read). Value: 0 - Manual position, 1 - Auto position.
    int32_t afRoiMode{0};

    /// Lens extender mode. Value depends on implementation but it is
    /// recommended to keep default values: 0 - no extender, 1 - x2 extender.
    int32_t extenderMode{0};

    /// Lens stabilization mode. Value depends on implementation but it is
    /// recommended to keep default values: 0 - no stabilization,
    /// 1 - stabilization.
    int32_t stabiliserMode{0};

    /// Autofocus range. Value depends on implementation.
    int32_t afRange{0};

    /// Current horizontal field of view, degrees. Field of view is calculated
    /// by lens controller according to initial params or by reading directly
    /// from lens hardware.
    float xFovDeg{1.0f};

    /// Current vertical field of view, degrees. Field of view is calculated by
    /// lens controller according to initial params or by reading directly from
    /// lens hardware.
    float yFovDeg{1.0f};

    /// Logging mode. Values: 0 - Disable, 1 - Only file, 2 - Only terminal,
    /// 3 - File and terminal.
    int32_t logMode{0};

    /// Lens temperature, degree (read only).
    float temperature{0.0f};

    /// Lens controller initialization status. Open status shows if the lens
    /// controller initialized or not but doesn't show if lens controller has
    /// communication with lens equipment. For example, if lens has serial port
    /// lens controller connects to serial port (opens serial port file in OS)
    /// but lens can be not active (no power). In this case open status just
    /// shows that lens controller has opened serial port.
    /// Values: false - not open (not initialized), true - open (initialized).
    bool isOpen{false};

    /// Lens type. Value depends on implementation. Type allows to lens
    /// initialize necessary parameters for particular lens hardware.
    int32_t type{0};

    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    float custom1{0.0f};

    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    float custom2{0.0f};

    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    float custom3{0.0f};

    /// List of points to calculate field of view. Lens controller should
    /// calculate FOV table according to given list of points using
    /// approximation.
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

    /**
     * @brief Encode (serialize) params.
     *
     * The fields initString and fovPoints are not encoded. The encoded data
     * has a fixed layout: 1 byte of the data type (0x02), 2 bytes of the major
     * and the minor version of the format, 7 bytes of the mask of the fields
     * and the fields selected by the mask in the order of LensParamsMask. The
     * first field is the most significant bit of the first byte of the mask,
     * and the last 6 bits of the mask are 0. An integer field and a float
     * field are stored as 4 bytes, the least significant byte first (a float
     * field as its IEEE 754 single precision value), a boolean field is stored
     * as 1 byte (0 or 1). The data does not depend on the byte order of the
     * computer.
     *
     * @param data Pointer to the output data buffer of bufferSize bytes. Must
     * not be nullptr. The pointer is used only during the call.
     * @param bufferSize Size of the data buffer, bytes. Must be at least 201
     * bytes (size of the header and all fields).
     * @param size Size of the encoded data, bytes. Set to 0 if the params were
     * not encoded.
     * @param mask Pointer to the mask of the fields. If nullptr all fields are
     * encoded. A field with false flag is not encoded. The pointer is used
     * only during the call.
     * @return TRUE if the params are encoded (serialized) or FALSE if not
     * (data is nullptr or the buffer is too small). If FALSE is returned the
     * buffer is not changed.
     */
    [[nodiscard]] bool encode(
            uint8_t* data, int32_t bufferSize, int32_t& size,
            LensParamsMask* mask = nullptr) const;

    /**
     * @brief Decode (deserialize) params encoded by encode(...) method.
     *
     * The method checks the data type, the version, the unused bits of the
     * mask and the size of the data before reading each field. A field which
     * is not in the data is set to 0 (false for a boolean field), initString
     * and fovPoints are set to empty. The values of the fields are not checked
     * against any range: the lens controller must validate them before use.
     * Bytes after the last decoded field are ignored.
     *
     * @param data Pointer to the encoded data of dataSize bytes. Must not be
     * nullptr. The method does not change the data. The pointer is used only
     * during the call.
     * @param dataSize Size of the encoded data, bytes.
     * @return TRUE if the params are decoded or FALSE if not (data is nullptr,
     * the data type, the version or the mask is wrong, the data is too short,
     * or there is not enough memory). If FALSE is returned the object is not
     * changed.
     */
    [[nodiscard]] bool decode(uint8_t* data, int32_t dataSize);
};



/**
 * @brief IDs of the commands of a lens controller.
 *
 * The IDs are consecutive and start from 1. Lens::decodeCommand(...) accepts
 * the IDs from ZOOM_TELE to DETECT_HW_RANGES. A command which is added to the
 * enumeration is placed at its end, and the check in Lens.cpp uses the last
 * command.
 */
enum class LensCommand : int32_t
{
    /// Move zoom tele (in). Command doesn't have arguments. User should be able
    /// to set zoom movement speed via lens parameters.
    ZOOM_TELE = 1,
    /// Move zoom wide (out). Command doesn't have arguments. User should be
    /// able to set zoom movement speed via lens parameters.
    ZOOM_WIDE,
    /// Move zoom to position. Lens controller should have zoom range from
    /// 0 (full wide) to 65535 (full tele) regardless of the hardware value of
    /// the zoom position. If the minimum and maximum zoom position limits are
    /// set by the user in the lens parameters, the range of the hardware zoom
    /// position must be scaled to the user space 0-65535 range.
    /// Command argument: zoom position 0-65535. User should be able to set zoom
    /// movement speed via lens parameters.
    ZOOM_TO_POS,
    /// Stop zoom moving including stop zoom to position command.
    ZOOM_STOP,
    /// Move focus far. Command doesn't have arguments. User should be able to
    /// set focus movement speed via lens parameters.
    FOCUS_FAR,
    /// Move focus near. Command doesn't have arguments. User should be able to
    /// set focus movement speed via lens parameters.
    FOCUS_NEAR,
    /// Move focus to position. Lens controller should have focus range from 0
    /// (full near) to 65535 (full far) regardless of the hardware value of the
    /// focus position. If the minimum and maximum focus position limits are
    /// set by the user in the lens parameters, the range of the hardware focus
    /// position must be scaled to the 0-65535 user space range.
    /// Command argument: focus position 0-65535. User should be able to set
    /// focus movement speed via lens parameters.
    FOCUS_TO_POS,
    /// Stop focus moving including stop focus to position command.
    FOCUS_STOP,
    /// Move iris open. Command doesn't have arguments. User should be able to
    /// set iris movement speed via lens parameters.
    IRIS_OPEN,
    /// Move iris close. Command doesn't have arguments. User should be able
    /// to set iris movement speed via lens parameters.
    IRIS_CLOSE,
    /// Move iris to position. Lens controller should have iris range
    /// from 0 (full close) to 65535 (full open) regardless of the hardware
    /// value of the iris position. If the minimum and maximum iris position
    /// limits are set by the user in the lens parameters, the range of the
    /// hardware iris position must be scaled to the 0-65535 user space range.
    /// Command argument: iris position 0-65535. User should be able to set
    /// iris movement speed via lens parameters.
    IRIS_TO_POS,
    /// Stop iris moving including stop iris to position command.
    /// Command doesn't have arguments.
    IRIS_STOP,
    /// Start autofocus. Command doesn't have arguments.
    AF_START,
    /// Stop autofocus. Command doesn't have arguments.
    AF_STOP,
    /// Restart lens controller.
    RESTART,
    /// Detect zoom and focus hardware ranges. After execution this command the
    /// lens controller should automatically set at least parameters
    /// (LensParam enum): ZOOM_HW_TELE_LIMIT, ZOOM_HW_WIDE_LIMIT,
    /// FOCUS_HW_FAR_LIMIT and FOCUS_HW_NEAR_LIMIT.
    DETECT_HW_RANGES
};



/**
 * @brief IDs of the params of a lens controller.
 *
 * The IDs are consecutive and start from 1. Lens::decodeCommand(...) accepts
 * the IDs from ZOOM_POS to CUSTOM_3. A param which is added to the
 * enumeration is placed at its end, and the check in Lens.cpp uses the last
 * param.
 */
enum class LensParam : int32_t
{
    /// Zoom position. Setting a parameter is equivalent to the command
    /// ZOOM_TO_POS. Lens controller should have zoom range from 0 (full wide)
    /// to 65535 (full tele) regardless of the hardware value of the zoom
    /// position. If the minimum and maximum zoom position limits are set by
    /// the user in the lens parameters, the range of the hardware zoom position
    /// must be scaled to the user space 0-65535 range. Parameter value: zoom
    /// position 0-65535. User should be able to set zoom movement speed via
    /// lens parameters.
    ZOOM_POS = 1,
    /// Hardware zoom position. Parameter value depends on implementation and
    /// lens hardware.
    ZOOM_HW_POS,
    /// Focus position. Setting a parameter is equivalent to the command
    /// FOCUS_TO_POS. Lens controller should have focus range from 0 (full near)
    /// to 65535 (full far) regardless of the hardware value of the focus
    /// position. If the minimum and maximum focus position limits are set by
    /// the user in the lens parameters, the range of the hardware focus
    /// position must be scaled to the 0-65535 user space range. Parameter
    /// value: focus position 0-65535. User should be able to set focus movement
    /// speed via lens parameters.
    FOCUS_POS,
    /// Hardware focus position. Parameter value depends on implementation and
    /// lens hardware.
    FOCUS_HW_POS,
    /// Iris position. Setting a parameter is equivalent to the command
    /// IRIS_TO_POS. Lens controller should have iris range from 0 (full close)
    /// to 65535 (full open) regardless of the hardware value of the iris
    /// position. If the minimum and maximum iris position limits are set by the
    /// user in the lens parameters, the range of the hardware iris position
    /// must be scaled to the 0-65535 user space range. Parameter value: iris
    /// position 0-65535. User should be able to set iris movement speed via
    /// lens parameters.
    IRIS_POS,
    /// Hardware iris position. Parameter value depends on particular lens
    /// controller.
    IRIS_HW_POS,
    /// Focus mode. Parameter value depends on implementation but it is
    /// recommended to keep default values: 0 - Manual focus control,
    /// 1 - Auto focus control.
    FOCUS_MODE,
    /// Filter mode. Parameter value depends on implementation but it is
    /// recommended to keep default values: 0 - Filter on, 1 - Filter off.
    FILTER_MODE,
    /// Autofocus ROI top-left corner horizontal position in pixels.
    /// Autofocus ROI is rectangle.
    AF_ROI_X0,
    /// Autofocus ROI top-left corner vertical position in pixels.
    /// Autofocus ROI is rectangle.
    AF_ROI_Y0,
    /// Autofocus ROI bottom-right corner horizontal position in pixels.
    /// Autofocus ROI is rectangle.
    AF_ROI_X1,
    /// Autofocus ROI bottom-right corner vertical position in pixels.
    /// Autofocus ROI is rectangle.
    AF_ROI_Y1,
    /// Zoom speed. Lens controller should have zoom speed range from 0 to
    /// 100% of max hardware zoom speed (parameter ZOOM_HW_MAX_SPEED).
    /// If the user sets a new parameter value of the ZOOM_HW_SPEED the
    /// parameter ZOOM_SPEED must be updated automatically. Formula for
    /// calculating speed:
    /// ZOOM_SPEED = ( ZOOM_HW_SPEED / ZOOM_HW_MAX_SPEED) * 100.
    ZOOM_SPEED,
    /// Zoom hardware speed. Value depends on implementation and lens hardware.
    /// The value of the parameter must be <= ZOOM_HW_MAX_SPEED parameter.
    /// If the user sets a new parameter value of the ZOOM_SPEED parameter
    /// the parameter ZOOM_HW_SPEED must be updated automatically.
    /// Formula for calculating hardware speed:
    /// ZOOM_HW_SPEED = ( ZOOM_SPEED / 100 ) * ZOOM_HW_MAX_SPEED.
    ZOOM_HW_SPEED,
    /// Maximum zoom hardware speed. Value depends on implementation.
    /// If user sets new ZOOM_HW_MAX_SPEED value the parameter
    /// ZOOM_SPEED must be updated automatically. If new value of
    /// ZOOM_HW_MAX_SPEED parameter will be less than ZOOM_HW_SPEED the
    /// parameter ZOOM_HW_SPEED must be reduced automatically.
    ZOOM_HW_MAX_SPEED,
    /// Focus speed. Lens controller should have focus speed range from 0 to
    /// 100% of max hardware focus speed (parameter FOCUS_HW_MAX_SPEED).
    /// If the user sets a new parameter value of the FOCUS_HW_SPEED the
    /// parameter FOCUS_SPEED must be updated automatically. Formula for
    /// calculating speed: FOCUS_SPEED = ( FOCUS_HW_SPEED / FOCUS_HW_MAX_SPEED)
    /// * 100.
    FOCUS_SPEED,
    /// Focus hardware speed. Value depends on implementation and lens
    /// hardware. The value of the parameter must be <= FOCUS_HW_MAX_SPEED
    /// parameter. If the user sets a new parameter value of the FOCUS_SPEED
    /// parameter the parameter FOCUS_HW_SPEED must be updated automatically.
    /// Formula for calculating hardware speed:
    /// FOCUS_HW_SPEED = ( FOCUS_SPEED / 100 ) * FOCUS_HW_MAX_SPEED.
    FOCUS_HW_SPEED,
    /// Maximum focus hardware speed. Value depends on implementation.
    /// If user sets new FOCUS_HW_MAX_SPEED value the parameters
    /// FOCUS_SPEED and FOCUS_HW_SPEED must be updated by lens controller
    /// automatically. If new value of FOCUS_HW_MAX_SPEED parameter will be
    /// less than FOCUS_HW_SPEED the parameter FOCUS_HW_SPEED must be reduced
    /// automatically.
    FOCUS_HW_MAX_SPEED,
    /// Iris speed. Lens controller should have iris speed range from 0 to 100%
    /// of max hardware iris speed (parameter IRIS_HW_MAX_SPEED). If the user
    /// sets a new parameter value of the IRIS_HW_SPEED the parameter IRIS_SPEED
    /// must be updated automatically. Formula for calculating speed:
    /// IRIS_SPEED = ( IRIS_HW_SPEED / IRIS_HW_MAX_SPEED) * 100.
    IRIS_SPEED,
    /// Iris hardware speed. Value depends on implementation and lens hardware.
    /// The value of the parameter must be <= IRIS_HW_MAX_SPEED parameter.
    /// If the user sets a new parameter value of the IRIS_SPEED parameter
    /// the parameter IRIS_HW_SPEED must be updated automatically. Formula
    /// for calculating hardware speed:
    /// IRIS_HW_SPEED = ( IRIS_SPEED / 100 ) * IRIS_HW_MAX_SPEED.
    IRIS_HW_SPEED,
    /// Maximum iris hardware speed. Value depends on implementation. If user
    /// sets new IRIS_HW_MAX_SPEED value the parameters IRIS_SPEED and
    /// IRIS_HW_SPEED must be updated automatically. If new value of
    /// IRIS_HW_MAX_SPEED parameter will be less than IRIS_HW_SPEED the
    /// parameter IRIS_HW_SPEED must be reduced automatically.
    IRIS_HW_MAX_SPEED,
    /// Zoom hardware tele limit. Value depends on implementation and lens
    /// hardware. Lens controller should control zoom position. Lens controller
    /// should stop zoom moving if hardware zoom position will be out of limits.
    ZOOM_HW_TELE_LIMIT,
    /// Zoom hardware wide limit. Value depends on implementation and lens
    /// hardware. Lens controller should control zoom position. Lens controller
    /// should stop zoom moving if hardware zoom position will be out of limits.
    ZOOM_HW_WIDE_LIMIT,
    /// Focus hardware far limit. Value depends on implementation and lens
    /// hardware. Lens controller should control focus position. Lens controller
    /// should stop focus moving if hardware focus position will be out of
    /// limits.
    FOCUS_HW_FAR_LIMIT,
    /// Focus hardware near limit. Value depends on implementation and lens
    /// hardware. Lens controller should control focus position. Lens controller
    /// should stop focus moving if hardware focus position will be out of
    /// limits.
    FOCUS_HW_NEAR_LIMIT,
    /// Iris hardware open limit. Value depends on implementation and lens
    /// hardware. Lens controller should control iris position. Lens controller
    /// should stop iris moving if hardware iris position will be out of limits.
    IRIS_HW_OPEN_LIMIT,
    /// Iris hardware close limit. Value depends on implementation and lens
    /// hardware. Lens controller should control iris position. Lens controller
    /// should stop iris moving if hardware iris position will be out of limits.
    IRIS_HW_CLOSE_LIMIT,
    /// Focus factor if it was calculated. If not calculated must be -1.
    /// Value depends on particular lens controller.
    FOCUS_FACTOR,
    /// Lens connection status. Connection status shows if the lens controller
    /// has data exchange with lens equipment. For example, if lens has serial
    /// port lens controller connects to serial port
    /// (opens serial port file in OS) but lens can be not active (no power).
    /// In this case connection status shows that lens controller doesn't have
    /// data exchange with lens equipment (the value is 0). If lens controller
    /// has data exchange with lens equipment the value is 1. If lens controller
    /// not initialize the connection status always FALSE. Value: 0 - not
    /// connected. 1 - connected.
    IS_CONNECTED,
    /// Focus hardware speed in autofocus mode. Value depends on implementation
    /// and lens hardware.
    FOCUS_HW_AF_SPEED,
    /// Threshold for changes of focus factor to start refocus. Value:
    /// 0% - no check, 100% - changing x2.
    FOCUS_FACTOR_THRESHOLD,
    /// Timeout for automatic refocus in seconds. Value:
    /// 0 - no automatic refocus, 100000 - maximum value.
    REFOCUS_TIMEOUT_SEC,
    /// Flag about active autofocus algorithm. Value: 0 - autofocus not working,
    /// 1 - working.
    AF_IS_ACTIVE,
    /// Iris mode. Value depends on implementation but it is recommended to keep
    /// default values: 0 - manual iris control, 1 - auto iris control.
    IRIS_MODE,
    /// ROI width (pixels) for autofocus algorithm when lens controller detects
    /// ROI position automatically. Value: from 8 to (video frame width -
    /// AUTO_AF_ROI_BORDER * 2).
    AUTO_AF_ROI_WIDTH,
    /// ROI height (pixels) for autofocus algorithm when lens controller
    /// detects ROI position automatically. Value: from 8 to
    /// (video frame height - AUTO_AF_ROI_BORDER * 2).
    AUTO_AF_ROI_HEIGHT,
    /// Video frame border size (along vertical and horizontal axes).
    /// Value: border size from 0 to video frame
    /// min(video frame width/height) / 2.
    AUTO_AF_ROI_BORDER,
    /// AF ROI mode (write/read). Value: 0 - Manual position, 1 - Auto position.
    AF_ROI_MODE,
    /// Lens extender mode. Value depends on implementation but it is
    /// recommended to keep default values: 0 - no extender, 1 - x2 extender.
    EXTENDER_MODE,
    /// Lens stabilization mode. Value depends on implementation but it is
    /// recommended to keep default values: 0 - no stabilization,
    /// 1 - stabilization.
    STABILIZER_MODE,
    /// Autofocus range. Value depends on implementation.
    AF_RANGE,
    /// Current horizontal field of view, degrees. Field of view is calculated
    /// by lens controller according to initial params or by reading directly
    /// from lens hardware.
    X_FOV_DEG,
    /// Current vertical field of view, degrees. Field of view is calculated by
    /// lens controller according to initial params or by reading directly from
    /// lens hardware.
    Y_FOV_DEG,
    /// Logging mode. Values: 0 - Disable, 1 - Only file, 2 - Only terminal,
    /// 3 - File and terminal.
    LOG_MODE,
    /// Lens temperature, degree.
    TEMPERATURE,
    /// Lens controller initialization status. Open status shows if the lens
    /// controller initialized or not but doesn't show if lens controller has
    /// communication with lens equipment. For example, if lens has serial port
    /// lens controller connects to serial port (opens serial port file in OS)
    /// but lens can be not active (no power). In this case open status just
    /// shows that lens controller has opened serial port. Values: 0 - not open
    /// (not initialized), 1 - open (initialized).
    IS_OPEN,
    /// Lens type. Value depends on implementation. Type allows to lens
    /// initialize necessary parameters for particular lens hardware.
    TYPE,
    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    CUSTOM_1,
    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    CUSTOM_2,
    /// Lens custom parameter. Value depends on particular lens controller.
    /// Custom parameters used when particular lens equipment has specific
    /// unusual parameter.
    CUSTOM_3
};



/**
 * @brief Interface of a lens controller.
 *
 * The class has no data: it defines the methods which every lens controller
 * has, and it encodes and decodes commands. A lens controller is a class which
 * inherits the interface and defines all its virtual methods.
 *
 * @note The static methods are thread-safe and do not wait. A lens controller
 * must define the methods openLens(...), initLens(...), closeLens(),
 * setParam(...), getParam(...), getParams(...), executeCommand(...),
 * addVideoFrame(...) and decodeAndExecuteCommand(...) in such a way that they
 * can be called from different threads. How long a method can wait depends on
 * the lens controller.
 */
class Lens
{
public:

    /**
     * @brief Destructor.
     */
    virtual ~Lens() = default;

    /**
     * @brief Get the version of the library.
     * @return String of the version: "Major.Minor.Patch".
     */
    [[nodiscard]] static std::string getVersion();

    /**
     * @brief Open the lens controller.
     *
     * The method is used instead of initLens(...).
     *
     * @param initString Init string. The format depends on the lens controller
     * (see LensParams::initString).
     * @return TRUE if the lens controller is open or FALSE if not.
     */
    [[nodiscard]] virtual bool openLens(std::string initString) = 0;

    /**
     * @brief Open the lens controller with a set of params.
     *
     * The method is used instead of openLens(...).
     *
     * @param params Params of the lens controller. The init string is
     * LensParams::initString.
     * @return TRUE if the lens controller is open or FALSE if not.
     */
    [[nodiscard]] virtual bool initLens(LensParams& params) = 0;

    /**
     * @brief Close the lens controller.
     */
    virtual void closeLens() = 0;

    /**
     * @brief Get the open status of the lens controller.
     * @return TRUE if the lens controller is open or FALSE if not.
     */
    [[nodiscard]] virtual bool isLensOpen() = 0;

    /**
     * @brief Get the connection status.
     *
     * A lens controller can be open while the lens hardware does not answer.
     *
     * @return TRUE if the lens controller has data exchange with the lens
     * hardware or FALSE if not.
     */
    [[nodiscard]] virtual bool isLensConnected() = 0;

    /**
     * @brief Set the value of a param.
     * @param id ID of the param.
     * @param value Value of the param. The valid values depend on the lens
     * controller (see LensParam).
     * @return TRUE if the param is set or FALSE if not.
     */
    [[nodiscard]] virtual bool setParam(LensParam id, float value) = 0;

    /**
     * @brief Get the value of a param.
     * @param id ID of the param.
     * @return Value of the param or -1 if the param does not exist.
     */
    [[nodiscard]] virtual float getParam(LensParam id) = 0;

    /**
     * @brief Get all params.
     * @param params Output params object.
     */
    virtual void getParams(LensParams& params) = 0;

    /**
     * @brief Execute a command.
     * @param id ID of the command.
     * @param arg Argument of the command. The commands which need an argument
     * are described in LensCommand.
     * @return TRUE if the command is executed or FALSE if not.
     */
    [[nodiscard]] virtual bool executeCommand(
            LensCommand id, float arg = 0.0f) = 0;

    /**
     * @brief Add a video frame for the autofocus.
     *
     * A lens controller which has no autofocus of its own ignores the frame.
     *
     * @param frame Video frame. The lens controller must not change it.
     */
    virtual void addVideoFrame(Frame& frame) = 0;

    /**
     * @brief Encode a command which sets a param.
     *
     * The encoded command has 11 bytes: 1 byte of the data type (0x01), 2
     * bytes of the major and the minor version of the format, 4 bytes of the
     * ID and 4 bytes of the value (the IEEE 754 single precision value). The
     * least significant byte of the ID and of the value is the first. The ID
     * and the value are not checked.
     *
     * @param data Pointer to the output data buffer of at least 11 bytes. The
     * pointer is used only during the call.
     * @param size Size of the encoded command: 11 bytes, or 0 if data is
     * nullptr (nothing is encoded).
     * @param id ID of the param.
     * @param value Value of the param.
     */
    static void encodeSetParamCommand(
            uint8_t* data, int32_t& size, LensParam id, float value);

    /**
     * @brief Encode a command.
     *
     * The encoded command has the layout which encodeSetParamCommand(...)
     * describes, with the data type 0x00 and the argument of the command as
     * the value. The ID and the argument are not checked.
     *
     * @param data Pointer to the output data buffer of at least 11 bytes. The
     * pointer is used only during the call.
     * @param size Size of the encoded command: 11 bytes, or 0 if data is
     * nullptr (nothing is encoded).
     * @param id ID of the command.
     * @param arg Argument of the command.
     */
    static void encodeCommand(
            uint8_t* data, int32_t& size, LensCommand id, float arg = 0.0f);

    /**
     * @brief Decode a command encoded by encodeCommand(...) or
     * encodeSetParamCommand(...) method.
     *
     * The method checks the size, the data type, the version and the ID, which
     * must be an ID of LensCommand or LensParam. The value is not checked: the
     * lens controller must validate it before use.
     *
     * @param data Pointer to the encoded command of size bytes. Must not be
     * nullptr. The method does not change the data. The pointer is used only
     * during the call.
     * @param size Size of the encoded command, bytes. Must be 11.
     * @param paramId Output ID of the param. It is set only if the method
     * returns 1.
     * @param commandId Output ID of the command. It is set only if the method
     * returns 0.
     * @param value Output value of the param or argument of the command. It is
     * not changed if the method returns -1.
     * @return 0 if a command is decoded, 1 if a command which sets a param is
     * decoded or -1 if the data is not valid.
     */
    [[nodiscard]] static int32_t decodeCommand(
            uint8_t* data, int32_t size, LensParam& paramId,
            LensCommand& commandId, float& value);

    /**
     * @brief Decode a command and execute it: a command is executed as
     * executeCommand(...) does, a param is set as setParam(...) does.
     * @param data Pointer to the encoded command of size bytes. The pointer is
     * used only during the call.
     * @param size Size of the encoded command, bytes.
     * @return TRUE if the command is decoded and executed or FALSE if not.
     */
    [[nodiscard]] virtual bool decodeAndExecuteCommand(
            uint8_t* data, int32_t size) = 0;

protected:

    /**
     * @brief Default constructor: the class is only a base of lens controllers.
     */
    Lens() = default;

    /**
     * @brief Copy constructor.
     */
    Lens(const Lens&) = default;

    /**
     * @brief Move constructor.
     */
    Lens(Lens&&) noexcept = default;

    /**
     * @brief Copy assignment operator.
     * @return Reference to this object.
     */
    Lens& operator=(const Lens&) & = default;

    /**
     * @brief Move assignment operator.
     * @return Reference to this object.
     */
    Lens& operator=(Lens&&) & noexcept = default;
};
}



// Compatibility: all names of namespace rapidpixel are also available in
// namespace cr::lens.
namespace cr
{
namespace lens
{
using namespace ::rapidpixel;
}
}

#endif
