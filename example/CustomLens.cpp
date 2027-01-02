#include "CustomLens.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <mutex>
#include <string>
#include <type_traits>
#include <utility>
#include "CustomLensVersion.h"
#include "Frame.h"
#include "Lens.h"



namespace
{
/// Limit of the float values which can be converted to int32_t: 2^31. The
/// limit itself does not fit in int32_t, its negative value fits.
constexpr float INT32_LIMIT{2147483648.0f};
/// Smallest value of a param without a lower limit.
constexpr int32_t NO_MIN{std::numeric_limits<int32_t>::min()};
/// Largest value of a param without an upper limit.
constexpr int32_t NO_MAX{std::numeric_limits<int32_t>::max()};
/// Largest position of zoom, focus and iris: full tele, far or open.
constexpr int32_t POS_MAX{65535};
/// Largest speed of zoom, focus and iris, percent of the hardware speed.
constexpr int32_t SPEED_MAX{100};
/// Largest value of a mode which has two states.
constexpr int32_t MODE_MAX{1};
/// Largest logging mode: file and terminal.
constexpr int32_t LOG_MODE_MAX{3};
/// Largest timeout of the automatic refocus, seconds.
constexpr int32_t TIMEOUT_MAX{100000};
/// Smallest width and height of the automatic autofocus ROI, pixels.
constexpr int32_t ROI_SIZE_MIN{8};
/// Largest threshold of the focus factor, percent.
constexpr float THRESHOLD_MAX{100.0f};
/// Smallest value of a custom param: any finite value is valid.
constexpr float CUSTOM_MIN{std::numeric_limits<float>::lowest()};
/// Largest value of a custom param.
constexpr float CUSTOM_MAX{std::numeric_limits<float>::max()};
/// Largest size of the init string, bytes.
constexpr size_t MAX_INIT_STRING_SIZE{256U};
/// Largest number of the points of the field of view.
constexpr size_t MAX_FOV_POINTS{256U};
/// Value which getParam(...) returns for an unknown param.
constexpr float UNKNOWN_PARAM_VALUE{-1.0f};
/// Number of the integer params.
constexpr size_t INTEGER_PARAMS_NUMBER{39U};



/// Description of an integer param.
struct IntegerParam
{
    /// ID of the param.
    rapidpixel::LensParam id{rapidpixel::LensParam::ZOOM_POS};
    /// Field of the params which holds the value.
    int32_t rapidpixel::LensParams::* field{nullptr};
    /// Smallest valid value.
    int32_t minValue{0};
    /// Largest valid value.
    int32_t maxValue{0};
};



/// Get the table of the integer params. It is the only list of their fields
/// and valid values: the check of all params, setParam(...) and getParam(...)
/// use it.
[[nodiscard]] std::array<IntegerParam, INTEGER_PARAMS_NUMBER>
getIntegerParams() noexcept
{
    using Id = rapidpixel::LensParam;
    using Params = rapidpixel::LensParams;
    return
    {
        {
            {Id::ZOOM_POS, &Params::zoomPos, 0, POS_MAX},
            {Id::ZOOM_HW_POS, &Params::zoomHwPos, NO_MIN, NO_MAX},
            {Id::FOCUS_POS, &Params::focusPos, 0, POS_MAX},
            {Id::FOCUS_HW_POS, &Params::focusHwPos, NO_MIN, NO_MAX},
            {Id::IRIS_POS, &Params::irisPos, 0, POS_MAX},
            {Id::IRIS_HW_POS, &Params::irisHwPos, NO_MIN, NO_MAX},
            {Id::FOCUS_MODE, &Params::focusMode, 0, MODE_MAX},
            {Id::FILTER_MODE, &Params::filterMode, 0, MODE_MAX},
            {Id::AF_ROI_X0, &Params::afRoiX0, 0, NO_MAX},
            {Id::AF_ROI_Y0, &Params::afRoiY0, 0, NO_MAX},
            {Id::AF_ROI_X1, &Params::afRoiX1, 0, NO_MAX},
            {Id::AF_ROI_Y1, &Params::afRoiY1, 0, NO_MAX},
            {Id::ZOOM_SPEED, &Params::zoomSpeed, 0, SPEED_MAX},
            {Id::ZOOM_HW_SPEED, &Params::zoomHwSpeed, NO_MIN, NO_MAX},
            {Id::ZOOM_HW_MAX_SPEED, &Params::zoomHwMaxSpeed, NO_MIN, NO_MAX},
            {Id::FOCUS_SPEED, &Params::focusSpeed, 0, SPEED_MAX},
            {Id::FOCUS_HW_SPEED, &Params::focusHwSpeed, NO_MIN, NO_MAX},
            {Id::FOCUS_HW_MAX_SPEED, &Params::focusHwMaxSpeed, NO_MIN, NO_MAX},
            {Id::IRIS_SPEED, &Params::irisSpeed, 0, SPEED_MAX},
            {Id::IRIS_HW_SPEED, &Params::irisHwSpeed, NO_MIN, NO_MAX},
            {Id::IRIS_HW_MAX_SPEED, &Params::irisHwMaxSpeed, NO_MIN, NO_MAX},
            {Id::ZOOM_HW_TELE_LIMIT, &Params::zoomHwTeleLimit, NO_MIN, NO_MAX},
            {Id::ZOOM_HW_WIDE_LIMIT, &Params::zoomHwWideLimit, NO_MIN, NO_MAX},
            {Id::FOCUS_HW_FAR_LIMIT, &Params::focusHwFarLimit, NO_MIN, NO_MAX},
            {Id::FOCUS_HW_NEAR_LIMIT, &Params::focusHwNearLimit,
             NO_MIN, NO_MAX},
            {Id::IRIS_HW_OPEN_LIMIT, &Params::irisHwOpenLimit, NO_MIN, NO_MAX},
            {Id::IRIS_HW_CLOSE_LIMIT, &Params::irisHwCloseLimit,
             NO_MIN, NO_MAX},
            {Id::FOCUS_HW_AF_SPEED, &Params::afHwSpeed, NO_MIN, NO_MAX},
            {Id::REFOCUS_TIMEOUT_SEC, &Params::refocusTimeoutSec,
             0, TIMEOUT_MAX},
            {Id::IRIS_MODE, &Params::irisMode, 0, MODE_MAX},
            {Id::AUTO_AF_ROI_WIDTH, &Params::autoAfRoiWidth,
             ROI_SIZE_MIN, NO_MAX},
            {Id::AUTO_AF_ROI_HEIGHT, &Params::autoAfRoiHeight,
             ROI_SIZE_MIN, NO_MAX},
            {Id::AUTO_AF_ROI_BORDER, &Params::autoAfRoiBorder, 0, NO_MAX},
            {Id::AF_ROI_MODE, &Params::afRoiMode, 0, MODE_MAX},
            {Id::EXTENDER_MODE, &Params::extenderMode, 0, MODE_MAX},
            {Id::STABILIZER_MODE, &Params::stabiliserMode, 0, MODE_MAX},
            {Id::AF_RANGE, &Params::afRange, NO_MIN, NO_MAX},
            {Id::LOG_MODE, &Params::logMode, 0, LOG_MODE_MAX},
            {Id::TYPE, &Params::type, NO_MIN, NO_MAX}
        }
    };
}



/// Find the description of an integer param. Returns false if the param is not
/// an integer param or does not exist.
[[nodiscard]] bool findIntegerParam(
        rapidpixel::LensParam id, IntegerParam& result) noexcept
{
    const std::array<IntegerParam, INTEGER_PARAMS_NUMBER> params{
        getIntegerParams()};
    for (const IntegerParam& param : params)
    {
        if (param.id == id)
        {
            result = param;
            return true;
        }
    }
    return false;
}



/// Check if a value is inside of a range. The check is false for NaN.
template <class Value>
[[nodiscard]] bool isInRange(
        Value value, Value minValue, Value maxValue) noexcept
{
    static_assert(
            std::is_same_v<Value, int32_t> || std::is_same_v<Value, float>,
            "type of the value must be int32_t or float");
    return (value >= minValue) && (value <= maxValue);
}



/// Set an integer field if the value is valid.
[[nodiscard]] bool setInteger(
        int32_t& field, float value, int32_t minValue,
        int32_t maxValue) noexcept
{
    // A conversion of NaN or of a value outside of the range of int32_t is
    // undefined: the value is checked before the conversion. The comparisons
    // are false for NaN.
    if ((value >= -INT32_LIMIT) && (value < INT32_LIMIT))
    {
        const int32_t number{static_cast<int32_t>(value)};
        if (isInRange(number, minValue, maxValue))
        {
            field = number;
            return true;
        }
    }
    return false;
}



/// Set a float field if the value is valid.
[[nodiscard]] bool setFloat(
        float& field, float value, float minValue, float maxValue) noexcept
{
    if (isInRange(value, minValue, maxValue))
    {
        field = value;
        return true;
    }
    return false;
}



/// Check the params which the user sets.
[[nodiscard]] bool isValid(const rapidpixel::LensParams& params) noexcept
{
    const std::array<IntegerParam, INTEGER_PARAMS_NUMBER> integerParams{
        getIntegerParams()};
    for (const IntegerParam& param : integerParams)
    {
        if (!isInRange(params.*param.field, param.minValue, param.maxValue))
        {
            return false;
        }
    }
    return (params.initString.size() <= MAX_INIT_STRING_SIZE) &&
           (params.fovPoints.size() <= MAX_FOV_POINTS) &&
           isInRange(params.focusFactorThreshold, 0.0f, THRESHOLD_MAX) &&
           isInRange(params.custom1, CUSTOM_MIN, CUSTOM_MAX) &&
           isInRange(params.custom2, CUSTOM_MIN, CUSTOM_MAX) &&
           isInRange(params.custom3, CUSTOM_MIN, CUSTOM_MAX);
}
}



std::string rapidpixel::CustomLens::getVersion()
{
    return std::string{CUSTOM_LENS_VERSION};
}



bool rapidpixel::CustomLens::openLens(std::string initString)
{
    // The init string comes from outside: its size is limited.
    if (initString.size() > MAX_INIT_STRING_SIZE)
    {
        return false;
    }

    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    // A real lens controller opens the port of the lens hardware here.
    m_params.initString = std::move(initString);
    m_params.isOpen = true;
    m_params.isConnected = true;

    return true;
}



bool rapidpixel::CustomLens::initLens(rapidpixel::LensParams& params)
{
    // The params are used only if all values are valid.
    if (!isValid(params))
    {
        return false;
    }

    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    m_params = params;
    m_params.isOpen = true;
    m_params.isConnected = true;

    return true;
}



void rapidpixel::CustomLens::closeLens()
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    m_params.isOpen = false;
    m_params.isConnected = false;
}



bool rapidpixel::CustomLens::isLensOpen()
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    return m_params.isOpen;
}



bool rapidpixel::CustomLens::isLensConnected()
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    return m_params.isConnected;
}



bool rapidpixel::CustomLens::setParam(rapidpixel::LensParam id, float value)
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    // Integer params.
    IntegerParam param{};
    if (findIntegerParam(id, param))
    {
        return setInteger(m_params.*param.field, value, param.minValue,
                          param.maxValue);
    }

    // Float params.
    bool result{false};
    switch (id)
    {
    case LensParam::FOCUS_FACTOR_THRESHOLD:
        result = setFloat(m_params.focusFactorThreshold, value, 0.0f,
                          THRESHOLD_MAX);
        break;

    case LensParam::CUSTOM_1:
        result = setFloat(m_params.custom1, value, CUSTOM_MIN, CUSTOM_MAX);
        break;

    case LensParam::CUSTOM_2:
        result = setFloat(m_params.custom2, value, CUSTOM_MIN, CUSTOM_MAX);
        break;

    case LensParam::CUSTOM_3:
        result = setFloat(m_params.custom3, value, CUSTOM_MIN, CUSTOM_MAX);
        break;

    default:
        // The other params are read only or unknown.
        break;
    }

    return result;
}



float rapidpixel::CustomLens::getParam(rapidpixel::LensParam id)
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    // Integer params. A value which float cannot represent is rounded.
    IntegerParam param{};
    if (findIntegerParam(id, param))
    {
        return static_cast<float>(m_params.*param.field);
    }

    // Boolean and float params.
    float value{UNKNOWN_PARAM_VALUE};
    switch (id)
    {
    case LensParam::FOCUS_FACTOR:
        value = m_params.focusFactor;
        break;

    case LensParam::IS_CONNECTED:
        value = m_params.isConnected ? 1.0f : 0.0f;
        break;

    case LensParam::FOCUS_FACTOR_THRESHOLD:
        value = m_params.focusFactorThreshold;
        break;

    case LensParam::AF_IS_ACTIVE:
        value = m_params.afIsActive ? 1.0f : 0.0f;
        break;

    case LensParam::X_FOV_DEG:
        value = m_params.xFovDeg;
        break;

    case LensParam::Y_FOV_DEG:
        value = m_params.yFovDeg;
        break;

    case LensParam::TEMPERATURE:
        value = m_params.temperature;
        break;

    case LensParam::IS_OPEN:
        value = m_params.isOpen ? 1.0f : 0.0f;
        break;

    case LensParam::CUSTOM_1:
        value = m_params.custom1;
        break;

    case LensParam::CUSTOM_2:
        value = m_params.custom2;
        break;

    case LensParam::CUSTOM_3:
        value = m_params.custom3;
        break;

    default:
        // Unknown ID: the value for an unknown param is returned.
        break;
    }

    return value;
}



void rapidpixel::CustomLens::getParams(rapidpixel::LensParams& params)
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    params = m_params;
}



bool rapidpixel::CustomLens::executeCommand(
        rapidpixel::LensCommand id, float arg)
{
    const std::lock_guard<std::mutex> lock{m_paramsMutex};

    bool result{true};
    switch (id)
    {
    case LensCommand::ZOOM_TELE:
    case LensCommand::ZOOM_WIDE:
    case LensCommand::ZOOM_STOP:
    case LensCommand::FOCUS_FAR:
    case LensCommand::FOCUS_NEAR:
    case LensCommand::FOCUS_STOP:
    case LensCommand::IRIS_OPEN:
    case LensCommand::IRIS_CLOSE:
    case LensCommand::IRIS_STOP:
    case LensCommand::RESTART:
    case LensCommand::DETECT_HW_RANGES:
        // A real lens controller sends the command to the lens hardware here.
        break;

    case LensCommand::ZOOM_TO_POS:
        result = setInteger(m_params.zoomPos, arg, 0, POS_MAX);
        break;

    case LensCommand::FOCUS_TO_POS:
        result = setInteger(m_params.focusPos, arg, 0, POS_MAX);
        break;

    case LensCommand::IRIS_TO_POS:
        result = setInteger(m_params.irisPos, arg, 0, POS_MAX);
        break;

    case LensCommand::AF_START:
        m_params.afIsActive = true;
        break;

    case LensCommand::AF_STOP:
        m_params.afIsActive = false;
        break;

    default:
        // Unknown ID: the command is not executed.
        result = false;
        break;
    }

    return result;
}



void rapidpixel::CustomLens::addVideoFrame(rapidpixel::Frame&)
{
    // The example has no autofocus: the frame is not used.
}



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
