#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include "ConfigReader.h"
#include "Frame.h"
#include "Lens.h"
#include "LensVersion.h"



namespace
{
/// Number of the fields of the params which are encoded.
constexpr size_t FIELDS_NUMBER{50U};
/// Size of the header of the encoded params: data type, version and mask.
constexpr size_t HEADER_SIZE{10U};
/// Size of the encoded params with all fields, bytes.
constexpr size_t MAX_ENCODED_SIZE{201U};
/// Size of the encoded params with all fields in the type of the methods.
constexpr int32_t MAX_ENCODED_SIZE_INT{201};
/// Position of the data type byte in the encoded data.
constexpr size_t TYPE_POS{0U};
/// Position of the major version byte in the encoded data.
constexpr size_t MAJOR_POS{1U};
/// Position of the minor version byte in the encoded data.
constexpr size_t MINOR_POS{2U};
/// Position of the mask in the encoded params.
constexpr size_t MASK_POS{3U};
/// Position of the last byte of the mask in the encoded params.
constexpr size_t LAST_MASK_POS{9U};
/// Bits of the last byte of the mask which no field uses.
constexpr uint32_t UNUSED_MASK_BITS{0x3FU};
/// Number of the bits of the last byte of the mask which no field uses.
constexpr uint32_t UNUSED_MASK_BITS_NUMBER{6U};
/// Data type byte of the encoded params.
constexpr uint32_t PARAMS_DATA_TYPE{0x02U};
/// Data type byte of an encoded command.
constexpr uint32_t COMMAND_DATA_TYPE{0x00U};
/// Data type byte of an encoded command which sets a param.
constexpr uint32_t SET_PARAM_DATA_TYPE{0x01U};
/// Major version byte of the encoded data. It is a number and not the version
/// of the library: a change of the format must fail the tests.
constexpr uint32_t MAJOR_VERSION{4U};
/// Minor version byte of the encoded data.
constexpr uint32_t MINOR_VERSION{4U};
/// Position of the ID in an encoded command.
constexpr size_t ID_POS{3U};
/// Size of an encoded command, bytes.
constexpr size_t COMMAND_SIZE{11U};
/// Size of an encoded command in the type of the methods.
constexpr int32_t COMMAND_SIZE_INT{11};
/// Number of the commands: their IDs are from 1 to this number.
constexpr int32_t COMMANDS_NUMBER{16};
/// Number of the params: their IDs are from 1 to this number.
constexpr int32_t PARAMS_NUMBER{50};
/// ID of the command RESTART.
constexpr int32_t RESTART_ID{15};

/// Number of bits in a byte.
constexpr uint32_t BITS_IN_BYTE{8U};
/// Number of bits in a byte in the type of an index.
constexpr size_t BITS_IN_BYTE_SIZE{8U};
/// Bits of one byte in a 32-bit value.
constexpr uint32_t BYTE_MASK{0xFFU};
/// Number of different values of a byte.
constexpr uint32_t BYTE_VALUES_NUMBER{256U};
/// Most significant bit of a byte: the first field of a byte of the mask.
constexpr uint32_t FIRST_BIT{0x80U};
/// Size of an integer and of a float in the encoded data, bytes.
constexpr size_t VALUE_SIZE{4U};

/// Number of random params in the encode / decode test.
constexpr int32_t RANDOM_PARAMS_NUMBER{3000};
/// Number of damaged data samples in the damaged data test.
constexpr int32_t DAMAGED_SAMPLES_NUMBER{30000};
/// Number of the kinds of damaged data: one of them is random data.
constexpr uint32_t DAMAGE_KINDS_NUMBER{8U};
/// Number of bytes added after valid data in the tests.
constexpr size_t EXTRA_BYTES_NUMBER{8U};
/// ID of a frame.
constexpr int32_t FRAME_ID{21};
/// Byte used to fill buffers: a changed byte shows a write.
constexpr uint8_t FILL_BYTE{0xCCU};
/// Value of the output size before a call: the call must change it.
constexpr int32_t SIZE_BEFORE_CALL{123};
/// Value of the output argument before a call: only a decoded command changes
/// it.
constexpr float VALUE_BEFORE_CALL{7.0f};
/// Value which getParam(...) returns for another param than the last one.
constexpr float UNKNOWN_PARAM_VALUE{-1.0f};
/// Fraction which a float field holds exactly.
constexpr float FRACTION{0.5f};
/// Value of a param in the tests of the interface.
constexpr float PARAM_VALUE{2.0f};
/// Argument of a command in the tests of the interface.
constexpr float COMMAND_VALUE{3.0f};
/// Start value of the test random generator.
constexpr uint32_t RANDOM_SEED{20240915U};
/// Multiplier of the test random generator.
constexpr uint32_t RANDOM_MULTIPLIER{1664525U};
/// Increment of the test random generator.
constexpr uint32_t RANDOM_INCREMENT{1013904223U};
/// Number of the low bits of the generator state which are not used: their
/// period is short.
constexpr uint32_t RANDOM_DROPPED_BITS{8U};
/// Number of the high bits of a random number which the generator gives.
constexpr uint32_t RANDOM_HALF_BITS{16U};

/// JSON document with the params which makeNumberedParams() gives.
constexpr const char* JSON_DOCUMENT{
    R"({"lensParams":{"initString":"init","focusMode":7,"filterMode":8,)"
    R"("afRoiX0":9,"afRoiY0":10,"afRoiX1":11,"afRoiY1":12,)"
    R"("zoomHwMaxSpeed":15,"focusHwMaxSpeed":18,"irisHwMaxSpeed":21,)"
    R"("zoomHwTeleLimit":22,"zoomHwWideLimit":23,"focusHwFarLimit":24,)"
    R"("focusHwNearLimit":25,"irisHwOpenLimit":26,"irisHwCloseLimit":27,)"
    R"("afHwSpeed":30,"focusFactorThreshold":31.0,"refocusTimeoutSec":32,)"
    R"("irisMode":34,"autoAfRoiWidth":35,"autoAfRoiHeight":36,)"
    R"("autoAfRoiBorder":37,"afRoiMode":38,"extenderMode":39,)"
    R"("stabiliserMode":40,"afRange":41,"logMode":44,"type":47,)"
    R"("custom1":48.0,"custom2":49.0,"custom3":50.0,)"
    R"("fovPoints":[{"hwZoomPos":1,"xFovDeg":0.5,"yFovDeg":0.25},)"
    R"({"hwZoomPos":2,"xFovDeg":-1.0,"yFovDeg":0.0}]}})"};
/// True if a type has the fields of the params: it is the structure of the
/// params or the structure of the mask.
template <class Type>
constexpr bool HAS_FIELDS{
    std::is_same_v<const Type, const rapidpixel::LensParams> ||
    std::is_same_v<const Type, const rapidpixel::LensParamsMask>};

/// Encoded params or an encoded command.
using Data = std::vector<uint8_t>;



/// Type of a field in the encoded params.
enum class FieldType : int32_t
{
    /// Integer number: 4 bytes.
    INTEGER,
    /// Floating-point number: 4 bytes.
    FLOATING,
    /// Flag: 1 byte.
    FLAG
};



/// Value of one field of the params.
struct Field
{
    /// Name of the field.
    std::string name{};
    /// Type of the field.
    FieldType type{FieldType::INTEGER};
    /// Bits of the value: 0 or 1 for a flag.
    uint32_t bits{0U};
};



/// Name of a field and its value which the documentation gives.
struct NamedValue
{
    /// Name of the field.
    std::string name{};
    /// Value of the field.
    int32_t value{0};
};



/// Output of the method decodeCommand(...). The initial values are not the
/// values of any test: they show if the method changes the output.
struct DecodedCommand
{
    /// Result of the method.
    int32_t result{-1};
    /// ID of the param.
    rapidpixel::LensParam paramId{rapidpixel::LensParam::IRIS_POS};
    /// ID of the command.
    rapidpixel::LensCommand commandId{rapidpixel::LensCommand::IRIS_STOP};
    /// Value of the param or argument of the command.
    float value{VALUE_BEFORE_CALL};
};



/// Deterministic random generator of the tests: the results must be
/// reproducible on all platforms.
class TestRandom
{
public:

    /// Get next random number in [0, limit). The limit must not be 0.
    [[nodiscard]] uint32_t nextNumber(uint32_t limit) noexcept
    {
        return (nextState() >> RANDOM_DROPPED_BITS) % limit;
    }

    /// Get next 32 random bits.
    [[nodiscard]] uint32_t nextBits() noexcept
    {
        const uint32_t high{nextState() >> RANDOM_HALF_BITS};
        const uint32_t low{nextState() >> RANDOM_HALF_BITS};
        return (high << RANDOM_HALF_BITS) | low;
    }

private:

    /// Go to the next state of the generator.
    [[nodiscard]] uint32_t nextState() noexcept
    {
        m_state = (m_state * RANDOM_MULTIPLIER) + RANDOM_INCREMENT;
        return m_state;
    }

    /// State of the generator.
    uint32_t m_state{RANDOM_SEED};
};



/// Copy the bytes of a value into a value of another type of the same size:
/// the conversion between a number and its bits. It is the only function of
/// the test application with reinterpret_cast: a pointer to std::byte may
/// point to the bytes of any object.
template <class To, class From>
[[nodiscard]] To bitCast(const From& value) noexcept
{
    static_assert(sizeof(To) == sizeof(From), "sizes must be equal");
    static_assert(std::is_trivially_copyable_v<From>,
                  "source type must be trivially copyable");
    static_assert(std::is_trivially_copyable_v<To>,
                  "result type must be trivially copyable");
    To result{};
    const std::byte* const source{reinterpret_cast<const std::byte*>(&value)};
    std::byte* const target{reinterpret_cast<std::byte*>(&result)};
    static_cast<void>(std::copy_n(source, sizeof(To), target));
    return result;
}



/// Call visitor.visit(...) for every field of the params in the order of the
/// encoded data. The visitor must have a method visit(...) which takes the
/// name of a field and its value, for the type of every field. The mask has the
/// fields with the same names, so the same list gives its flags. The list is a
/// part of the test: it does not depend on the order which the library uses.
template <class Fields, class Visitor>
void visitFields(Fields& fields, Visitor& visitor)
{
    static_assert(HAS_FIELDS<Fields>, "type must be the params or the mask");
    visitor.visit("zoomPos", fields.zoomPos);
    visitor.visit("zoomHwPos", fields.zoomHwPos);
    visitor.visit("focusPos", fields.focusPos);
    visitor.visit("focusHwPos", fields.focusHwPos);
    visitor.visit("irisPos", fields.irisPos);
    visitor.visit("irisHwPos", fields.irisHwPos);
    visitor.visit("focusMode", fields.focusMode);
    visitor.visit("filterMode", fields.filterMode);
    visitor.visit("afRoiX0", fields.afRoiX0);
    visitor.visit("afRoiY0", fields.afRoiY0);
    visitor.visit("afRoiX1", fields.afRoiX1);
    visitor.visit("afRoiY1", fields.afRoiY1);
    visitor.visit("zoomSpeed", fields.zoomSpeed);
    visitor.visit("zoomHwSpeed", fields.zoomHwSpeed);
    visitor.visit("zoomHwMaxSpeed", fields.zoomHwMaxSpeed);
    visitor.visit("focusSpeed", fields.focusSpeed);
    visitor.visit("focusHwSpeed", fields.focusHwSpeed);
    visitor.visit("focusHwMaxSpeed", fields.focusHwMaxSpeed);
    visitor.visit("irisSpeed", fields.irisSpeed);
    visitor.visit("irisHwSpeed", fields.irisHwSpeed);
    visitor.visit("irisHwMaxSpeed", fields.irisHwMaxSpeed);
    visitor.visit("zoomHwTeleLimit", fields.zoomHwTeleLimit);
    visitor.visit("zoomHwWideLimit", fields.zoomHwWideLimit);
    visitor.visit("focusHwFarLimit", fields.focusHwFarLimit);
    visitor.visit("focusHwNearLimit", fields.focusHwNearLimit);
    visitor.visit("irisHwOpenLimit", fields.irisHwOpenLimit);
    visitor.visit("irisHwCloseLimit", fields.irisHwCloseLimit);
    visitor.visit("focusFactor", fields.focusFactor);
    visitor.visit("isConnected", fields.isConnected);
    visitor.visit("afHwSpeed", fields.afHwSpeed);
    visitor.visit("focusFactorThreshold", fields.focusFactorThreshold);
    visitor.visit("refocusTimeoutSec", fields.refocusTimeoutSec);
    visitor.visit("afIsActive", fields.afIsActive);
    visitor.visit("irisMode", fields.irisMode);
    visitor.visit("autoAfRoiWidth", fields.autoAfRoiWidth);
    visitor.visit("autoAfRoiHeight", fields.autoAfRoiHeight);
    visitor.visit("autoAfRoiBorder", fields.autoAfRoiBorder);
    visitor.visit("afRoiMode", fields.afRoiMode);
    visitor.visit("extenderMode", fields.extenderMode);
    visitor.visit("stabiliserMode", fields.stabiliserMode);
    visitor.visit("afRange", fields.afRange);
    visitor.visit("xFovDeg", fields.xFovDeg);
    visitor.visit("yFovDeg", fields.yFovDeg);
    visitor.visit("logMode", fields.logMode);
    visitor.visit("temperature", fields.temperature);
    visitor.visit("isOpen", fields.isOpen);
    visitor.visit("type", fields.type);
    visitor.visit("custom1", fields.custom1);
    visitor.visit("custom2", fields.custom2);
    visitor.visit("custom3", fields.custom3);
}



/// Reader of the fields: makes the list of the values of the params or of the
/// flags of a mask.
class FieldReader
{
public:

    /// Add an integer field.
    void visit(const char* name, int32_t value)
    {
        m_fields.push_back(
                Field{name, FieldType::INTEGER, bitCast<uint32_t>(value)});
    }

    /// Add a float field.
    void visit(const char* name, float value)
    {
        m_fields.push_back(
                Field{name, FieldType::FLOATING, bitCast<uint32_t>(value)});
    }

    /// Add a boolean field.
    void visit(const char* name, bool value)
    {
        m_fields.push_back(Field{name, FieldType::FLAG, value ? 1U : 0U});
    }

    /// Get the list of the fields.
    [[nodiscard]] std::vector<Field> fields() const
    {
        return m_fields;
    }

private:

    /// Fields which were added.
    std::vector<Field> m_fields{};
};



/// Writer of the fields: sets the values of the params or the flags of a mask
/// from a list of the bits of every field.
class FieldWriter
{
public:

    /// Constructor. bits: bits of the values, one element for every field.
    explicit FieldWriter(const std::vector<uint32_t>& bits)
        : m_bits{bits}
    {
    }

    /// Set an integer field.
    void visit(const char*, int32_t& value)
    {
        value = bitCast<int32_t>(nextBits());
    }

    /// Set a float field.
    void visit(const char*, float& value)
    {
        value = bitCast<float>(nextBits());
    }

    /// Set a boolean field.
    void visit(const char*, bool& value)
    {
        value = nextBits() != 0U;
    }

private:

    /// Get the bits of the next field.
    [[nodiscard]] uint32_t nextBits() noexcept
    {
        const uint32_t bits{m_bits[m_index]};
        ++m_index;
        return bits;
    }

    /// Bits of the values.
    std::vector<uint32_t> m_bits;
    /// Index of the next field.
    size_t m_index{0U};
};



/// Get the fields of the params or the flags of a mask.
template <class Fields>
[[nodiscard]] std::vector<Field> getFields(const Fields& fields)
{
    static_assert(HAS_FIELDS<Fields>, "type must be the params or the mask");
    FieldReader reader{};
    visitFields(fields, reader);
    return reader.fields();
}



/// Set the fields of the params or the flags of a mask.
template <class Fields>
void setFields(Fields& fields, const std::vector<uint32_t>& bits)
{
    static_assert(HAS_FIELDS<Fields>, "type must be the params or the mask");
    FieldWriter writer{bits};
    visitFields(fields, writer);
}



/// Get the size of a field in the encoded params, bytes.
[[nodiscard]] size_t fieldSize(const Field& field) noexcept
{
    return (field.type == FieldType::FLAG) ? size_t{1U} : VALUE_SIZE;
}



/// Get the bits which a number has in the type of a field.
[[nodiscard]] uint32_t numberBits(FieldType type, int32_t number) noexcept
{
    if (type == FieldType::FLOATING)
    {
        return bitCast<uint32_t>(static_cast<float>(number));
    }
    return bitCast<uint32_t>(number);
}



/// Make a point of the field of view.
[[nodiscard]] rapidpixel::FovPoint makePoint(
        int32_t position, float xFov, float yFov) noexcept
{
    rapidpixel::FovPoint point{};
    point.hwZoomPos = position;
    point.xFovDeg = xFov;
    point.yFovDeg = yFov;
    return point;
}



/// Make params from random numbers. All bit patterns of a number are used,
/// also NaN and infinity.
[[nodiscard]] rapidpixel::LensParams makeRandomParams(TestRandom& random)
{
    std::vector<uint32_t> bits(FIELDS_NUMBER);
    for (uint32_t& value : bits)
    {
        value = random.nextBits();
    }
    rapidpixel::LensParams params{};
    setFields(params, bits);
    // About a half of the flags is set.
    params.isConnected = random.nextNumber(2U) == 0U;
    params.afIsActive = random.nextNumber(2U) == 0U;
    params.isOpen = random.nextNumber(2U) == 0U;
    params.initString = "init " + std::to_string(random.nextNumber(BYTE_MASK));
    params.fovPoints.assign(static_cast<size_t>(random.nextNumber(3U)),
                            makePoint(1, 1.0f, -1.0f));
    return params;
}



/// Make params with values which are different from the default ones and from
/// 0: every number is the number of its field, every flag is true.
[[nodiscard]] rapidpixel::LensParams makeNumberedParams()
{
    rapidpixel::LensParams params{};
    std::vector<uint32_t> bits{};
    int32_t number{0};
    for (const Field& field : getFields(params))
    {
        ++number;
        bits.push_back(numberBits(field.type, number));
    }
    setFields(params, bits);
    params.initString = "init";
    params.fovPoints = {makePoint(1, FRACTION, FRACTION * FRACTION),
                        makePoint(2, -1.0f, 0.0f)};
    return params;
}



/// Make a mask whose flags are all equal.
[[nodiscard]] rapidpixel::LensParamsMask makeMask(bool flag)
{
    rapidpixel::LensParamsMask mask{};
    setFields(mask, std::vector<uint32_t>(FIELDS_NUMBER, flag ? 1U : 0U));
    return mask;
}



/// Make a mask with one flag which is different from all others.
[[nodiscard]] rapidpixel::LensParamsMask makeMask(size_t index, bool flag)
{
    std::vector<uint32_t> bits(FIELDS_NUMBER, flag ? 0U : 1U);
    bits[index] = flag ? 1U : 0U;
    rapidpixel::LensParamsMask mask{};
    setFields(mask, bits);
    return mask;
}



/// Make a mask from random numbers: a flag is set with the probability of 1
/// to the limit.
[[nodiscard]] rapidpixel::LensParamsMask makeRandomMask(
        TestRandom& random, uint32_t limit)
{
    std::vector<uint32_t> bits(FIELDS_NUMBER);
    for (uint32_t& value : bits)
    {
        value = (random.nextNumber(limit) == 0U) ? 1U : 0U;
    }
    rapidpixel::LensParamsMask mask{};
    setFields(mask, bits);
    return mask;
}



/// Get a byte of the data as a 32-bit value: operators are applied to 32-bit
/// operands only. The position must be inside the data.
[[nodiscard]] uint32_t byteAt(const Data& data, size_t pos) noexcept
{
    return static_cast<uint32_t>(data[pos]);
}



/// Add the least significant byte of a value to the data.
void addByte(Data& data, uint32_t value)
{
    data.push_back(static_cast<uint8_t>(value & BYTE_MASK));
}



/// Add a 32-bit value to the data: the least significant byte is the first.
void addValue(Data& data, uint32_t value)
{
    addByte(data, value);
    addByte(data, value >> BITS_IN_BYTE);
    addByte(data, value >> (2U * BITS_IN_BYTE));
    addByte(data, value >> (3U * BITS_IN_BYTE));
}



/// Get a 32-bit value from the data: the least significant byte is the first.
/// The 4 bytes must be inside the data.
[[nodiscard]] uint32_t valueAt(const Data& data, size_t pos)
{
    return byteAt(data, pos) | (byteAt(data, pos + 1U) << BITS_IN_BYTE) |
           (byteAt(data, pos + 2U) << (2U * BITS_IN_BYTE)) |
           (byteAt(data, pos + 3U) << (3U * BITS_IN_BYTE));
}



/// Add the value of a field to the data.
void addField(Data& data, const Field& field)
{
    if (field.type == FieldType::FLAG)
    {
        addByte(data, field.bits);
    }
    else
    {
        addValue(data, field.bits);
    }
}



/// Get the bits of a field from the data. The bytes of the field must be
/// inside the data.
[[nodiscard]] uint32_t fieldAt(const Data& data, size_t pos, FieldType type)
{
    if (type == FieldType::FLAG)
    {
        return byteAt(data, pos);
    }
    return valueAt(data, pos);
}



/// Make the encoded params by the description of the format.
[[nodiscard]] Data makeData(
        const rapidpixel::LensParams& params,
        const rapidpixel::LensParamsMask& mask)
{
    const std::vector<Field> fields{getFields(params)};
    const std::vector<Field> flags{getFields(mask)};
    Data data{};
    addByte(data, PARAMS_DATA_TYPE);
    addByte(data, MAJOR_VERSION);
    addByte(data, MINOR_VERSION);
    data.resize(HEADER_SIZE);
    for (size_t i{0U}; i < FIELDS_NUMBER; ++i)
    {
        if (flags[i].bits != 0U)
        {
            const size_t maskPos{MASK_POS + (i / BITS_IN_BYTE_SIZE)};
            const uint32_t bit{FIRST_BIT >> (i % BITS_IN_BYTE_SIZE)};
            data[maskPos] = static_cast<uint8_t>(byteAt(data, maskPos) | bit);
            addField(data, fields[i]);
        }
    }
    return data;
}



/// Read the bits of all fields by the description of the format. The data
/// must have a complete header. Returns false if a field is not inside the
/// data.
[[nodiscard]] bool readFields(const Data& data, std::vector<uint32_t>& bits)
{
    const std::vector<Field> fields{getFields(rapidpixel::LensParams{})};
    size_t pos{HEADER_SIZE};
    for (size_t i{0U}; i < FIELDS_NUMBER; ++i)
    {
        const uint32_t maskByte{
            byteAt(data, MASK_POS + (i / BITS_IN_BYTE_SIZE))};
        uint32_t value{0U};
        if ((maskByte & (FIRST_BIT >> (i % BITS_IN_BYTE_SIZE))) != 0U)
        {
            const size_t size{fieldSize(fields[i])};
            if ((data.size() - pos) < size)
            {
                return false;
            }
            value = fieldAt(data, pos, fields[i].type);
            pos += size;
        }
        bits.push_back(value);
    }
    return true;
}



/// Decode params by the description of the format. Returns false if the data
/// is not valid: the params are not changed.
[[nodiscard]] bool decodeData(const Data& data, rapidpixel::LensParams& params)
{
    if (data.size() < HEADER_SIZE)
    {
        return false;
    }
    if ((byteAt(data, TYPE_POS) != PARAMS_DATA_TYPE) ||
        (byteAt(data, MAJOR_POS) != MAJOR_VERSION) ||
        (byteAt(data, MINOR_POS) != MINOR_VERSION) ||
        ((byteAt(data, LAST_MASK_POS) & UNUSED_MASK_BITS) != 0U))
    {
        return false;
    }
    std::vector<uint32_t> bits{};
    if (!readFields(data, bits))
    {
        return false;
    }
    params = rapidpixel::LensParams{};
    setFields(params, bits);
    params.initString.clear();
    return true;
}



/// Print a failed check and return false.
[[nodiscard]] bool fail(const std::string& message)
{
    std::cout << message << std::endl;
    return false;
}



/// Run one test and print the result.
[[nodiscard]] bool runTest(const char* title, bool (*test)())
{
    std::cout << title << ":" << std::endl;
    const bool passed{test()};
    std::cout << (passed ? "OK" : "ERROR") << std::endl << std::endl;
    return passed;
}



/// Compare a number with the expected one.
[[nodiscard]] bool checkNumber(
        int64_t found, int64_t expected, const std::string& name)
{
    if (found != expected)
    {
        return fail(name + ": expected " + std::to_string(expected) +
                    ", found " + std::to_string(found));
    }
    return true;
}



/// Compare a 32-bit number with the expected one.
[[nodiscard]] bool checkNumber(
        int32_t found, int32_t expected, const std::string& name)
{
    return checkNumber(static_cast<int64_t>(found),
                       static_cast<int64_t>(expected), name);
}



/// Compare a text with the expected one.
[[nodiscard]] bool checkText(
        const std::string& found, const std::string& expected,
        const std::string& name)
{
    if (found != expected)
    {
        return fail(name + ": expected " + expected + ", found " + found);
    }
    return true;
}



/// Compare data with the expected data.
[[nodiscard]] bool checkData(
        const Data& found, const Data& expected, const std::string& name)
{
    if (found.size() != expected.size())
    {
        return fail(name + ": expected " + std::to_string(expected.size()) +
                    " bytes, found " + std::to_string(found.size()));
    }
    const size_t size{expected.size()};
    for (size_t i{0U}; i < size; ++i)
    {
        if (byteAt(found, i) != byteAt(expected, i))
        {
            return fail(name + ", byte " + std::to_string(i) + ": expected " +
                        std::to_string(byteAt(expected, i)) + ", found " +
                        std::to_string(byteAt(found, i)));
        }
    }
    return true;
}



/// Compare the bits of the fields with the expected ones.
[[nodiscard]] bool checkFields(
        const std::vector<Field>& found, const std::vector<Field>& expected,
        const std::string& name)
{
    bool passed{true};
    const size_t size{expected.size()};
    for (size_t i{0U}; i < size; ++i)
    {
        passed = checkNumber(static_cast<int64_t>(found[i].bits),
                             static_cast<int64_t>(expected[i].bits),
                             name + ", bits of " + expected[i].name) &&
                 passed;
    }
    return passed;
}



/// Compare params with the expected ones. Float values are compared by their
/// bits: NaN is equal to itself.
[[nodiscard]] bool checkParams(
        const rapidpixel::LensParams& found,
        const rapidpixel::LensParams& expected, const std::string& name)
{
    bool passed{checkFields(getFields(found), getFields(expected), name)};
    passed = checkText(found.initString, expected.initString,
                       name + ", initString") && passed;
    const size_t pointsNumber{expected.fovPoints.size()};
    if (found.fovPoints.size() != pointsNumber)
    {
        return fail(name + ": wrong number of fovPoints");
    }
    for (size_t i{0U}; i < pointsNumber; ++i)
    {
        const rapidpixel::FovPoint& first{found.fovPoints[i]};
        const rapidpixel::FovPoint& second{expected.fovPoints[i]};
        if ((first.hwZoomPos != second.hwZoomPos) ||
            (bitCast<uint32_t>(first.xFovDeg) !=
             bitCast<uint32_t>(second.xFovDeg)) ||
            (bitCast<uint32_t>(first.yFovDeg) !=
             bitCast<uint32_t>(second.yFovDeg)))
        {
            passed = fail(name + ": wrong element of fovPoints");
        }
    }
    return passed;
}



/// Copy test: the constructors and the assignments copy all fields.
[[nodiscard]] bool copyTest()
{
    // The source is changed after the copy: a copy shares nothing with it.
    const rapidpixel::LensParams params{makeNumberedParams()};
    rapidpixel::LensParams source{params};
    rapidpixel::LensParams constructed{source};
    rapidpixel::LensParams assigned{};
    assigned = source;
    source.fovPoints.front().hwZoomPos = 0;
    source.initString.clear();
    source.zoomPos = 0;
    bool passed{checkParams(constructed, params, "copy constructor")};
    passed = checkParams(assigned, params, "copy assignment") && passed;

    const rapidpixel::LensParams moved{std::move(constructed)};
    passed = checkParams(moved, params, "move constructor") && passed;
    source = std::move(assigned);
    passed = checkParams(source, params, "move assignment") && passed;
    return passed;
}



/// Default values test: the values which the documentation gives.
[[nodiscard]] bool defaultValuesTest()
{
    // The fields which are not in the list have the value 0 or false.
    const std::vector<NamedValue> values{
        {"zoomSpeed", 50},
        {"zoomHwSpeed", 50},
        {"zoomHwMaxSpeed", 50},
        {"focusSpeed", 50},
        {"focusHwSpeed", 50},
        {"focusHwMaxSpeed", 50},
        {"irisSpeed", 50},
        {"irisHwSpeed", 50},
        {"irisHwMaxSpeed", 50},
        {"zoomHwTeleLimit", 65535},
        {"focusHwFarLimit", 65535},
        {"irisHwOpenLimit", 65535},
        {"afHwSpeed", 50},
        {"autoAfRoiWidth", 150},
        {"autoAfRoiHeight", 150},
        {"autoAfRoiBorder", 100},
        {"xFovDeg", 1},
        {"yFovDeg", 1}};
    const rapidpixel::LensParams params{};
    const std::vector<Field> fields{getFields(params)};
    std::vector<Field> expected{fields};
    for (Field& field : expected)
    {
        field.bits = 0U;
        for (const NamedValue& value : values)
        {
            if (value.name == field.name)
            {
                field.bits = numberBits(field.type, value.value);
            }
        }
    }
    bool passed{checkFields(fields, expected, "default params")};
    passed = checkText(params.initString, "/dev/ttyUSB0;9600;20",
                       "default initString") && passed;
    passed = checkNumber(static_cast<int64_t>(params.fovPoints.size()),
                         int64_t{0}, "default number of fovPoints") && passed;

    // The default mask selects all fields.
    passed = checkFields(getFields(rapidpixel::LensParamsMask{}),
                         getFields(makeMask(true)), "default mask") && passed;

    rapidpixel::LensParams pointParams{};
    pointParams.fovPoints = {rapidpixel::FovPoint{}};
    rapidpixel::LensParams zeroParams{};
    zeroParams.fovPoints = {makePoint(0, 0.0f, 0.0f)};
    passed = checkParams(pointParams, zeroParams, "default point") && passed;
    return passed;
}



/// Encode params with the mask and decode them. The encoded data must be the
/// data which the description of the format gives, the bytes behind it must
/// stay untouched. The decoded object must have the selected fields and zero
/// in the other fields.
[[nodiscard]] bool checkEncodeDecode(
        const rapidpixel::LensParams& params,
        const rapidpixel::LensParamsMask& mask, const std::string& name)
{
    Data buffer(MAX_ENCODED_SIZE, FILL_BYTE);
    int32_t size{SIZE_BEFORE_CALL};
    rapidpixel::LensParamsMask usedMask{mask};
    if (!params.encode(buffer.data(), MAX_ENCODED_SIZE_INT, size, &usedMask))
    {
        return fail(name + ": params are not encoded");
    }
    Data expected{makeData(params, mask)};
    if (!checkNumber(static_cast<int64_t>(size),
                     static_cast<int64_t>(expected.size()),
                     name + ", encoded size"))
    {
        return false;
    }
    expected.resize(MAX_ENCODED_SIZE, FILL_BYTE);
    if (!checkData(buffer, expected, name))
    {
        return false;
    }

    // The data is in a buffer of its exact size: a read behind its end is
    // found by the sanitizers.
    Data data{buffer};
    data.resize(static_cast<size_t>(size));
    data.shrink_to_fit();
    rapidpixel::LensParams decoded{makeNumberedParams()};
    if (!decoded.decode(data.data(), size))
    {
        return fail(name + ": params are not decoded");
    }
    rapidpixel::LensParams expectedParams{};
    if (!decodeData(data, expectedParams))
    {
        return fail(name + ": encoded data is not valid");
    }
    return checkParams(decoded, expectedParams, name + ", decoded");
}



/// Format test: the encoded data of known params is compared with the bytes
/// which the documentation gives. The bytes are the same on every computer.
[[nodiscard]] bool formatTest()
{
    constexpr float CUSTOM_VALUE{-2.5f};
    rapidpixel::LensParams params{};
    params.zoomPos = -2;
    params.focusFactor = 1.0f;
    params.isConnected = true;
    params.custom3 = CUSTOM_VALUE;
    rapidpixel::LensParamsMask mask{makeMask(false)};
    mask.zoomPos = true;
    mask.focusFactor = true;
    mask.isConnected = true;
    mask.custom3 = true;
    // The bytes of the version (4 and 4) are numbers on purpose: a version
    // which changes the encoded data fails this test until the numbers are
    // changed.
    const Data expected{
        0x02U,
        0x04U, 0x04U,
        0x80U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x40U,
        0xFEU, 0xFFU, 0xFFU, 0xFFU,
        0x00U, 0x00U, 0x80U, 0x3FU,
        0x01U,
        0x00U, 0x00U, 0x20U, 0xC0U};

    Data buffer(MAX_ENCODED_SIZE, FILL_BYTE);
    int32_t size{SIZE_BEFORE_CALL};
    if (!params.encode(buffer.data(), MAX_ENCODED_SIZE_INT, size, &mask))
    {
        return fail("Params are not encoded");
    }
    if (!checkNumber(static_cast<int64_t>(size),
                     static_cast<int64_t>(expected.size()), "size"))
    {
        return false;
    }
    buffer.resize(expected.size());
    if (!checkData(buffer, expected, "encoded data"))
    {
        return false;
    }
    return checkEncodeDecode(params, mask, "documented params");
}



/// Test of params with every mask which selects one field and with every mask
/// which selects all fields except one.
[[nodiscard]] bool singleFieldsTest()
{
    bool passed{true};
    const rapidpixel::LensParams params{makeNumberedParams()};
    const std::vector<Field> fields{getFields(params)};
    for (size_t i{0U}; i < FIELDS_NUMBER; ++i)
    {
        const std::string name{fields[i].name};
        passed = checkEncodeDecode(params, makeMask(i, true),
                                   "only " + name) && passed;
        passed = checkEncodeDecode(params, makeMask(i, false),
                                   "all except " + name) && passed;
    }
    return passed;
}



/// Encode / decode test: random params with random masks.
[[nodiscard]] bool encodeDecodeTest()
{
    TestRandom random{};
    const rapidpixel::LensParams params{makeNumberedParams()};
    bool passed{checkEncodeDecode(params, makeMask(true), "all fields")};
    passed = checkEncodeDecode(params, makeMask(false), "no fields") && passed;
    for (int32_t i{0}; i < RANDOM_PARAMS_NUMBER; ++i)
    {
        const rapidpixel::LensParams randomParams{makeRandomParams(random)};
        const rapidpixel::LensParamsMask mask{
            makeRandomMask(random, 2U + random.nextNumber(4U))};
        if (!checkEncodeDecode(randomParams, mask,
                               "random params " + std::to_string(i)))
        {
            return false;
        }
    }
    return passed;
}



/// Test of the buffer of encode(...): a pointer which is nullptr and a buffer
/// which is too small for all fields are rejected with every mask, nothing is
/// written and the size is 0.
[[nodiscard]] bool encodeBufferTest()
{
    const rapidpixel::LensParams params{makeNumberedParams()};
    int32_t size{SIZE_BEFORE_CALL};
    bool passed{true};
    if (params.encode(nullptr, MAX_ENCODED_SIZE_INT, size))
    {
        passed = fail("Encoding into nullptr is not rejected");
    }
    passed = checkNumber(size, 0, "size after nullptr") && passed;

    rapidpixel::LensParamsMask noFields{makeMask(false)};
    const std::vector<rapidpixel::LensParamsMask*> masks{nullptr, &noFields};
    const std::vector<int32_t> badSizes{
        std::numeric_limits<int32_t>::min(), -1, 0, 1, 10, 100, 200};
    const Data untouched(MAX_ENCODED_SIZE, FILL_BYTE);
    for (rapidpixel::LensParamsMask* const mask : masks)
    {
        for (const int32_t bufferSize : badSizes)
        {
            const std::string name{"buffer size " + std::to_string(bufferSize)};
            Data buffer{untouched};
            size = SIZE_BEFORE_CALL;
            if (params.encode(buffer.data(), bufferSize, size, mask))
            {
                passed = fail(name + " is not rejected");
            }
            passed = checkNumber(size, 0, name + ", size") && passed;
            passed = checkData(buffer, untouched, name) && passed;
        }
    }

    // Without a mask all fields are encoded.
    Data buffer(MAX_ENCODED_SIZE, FILL_BYTE);
    if (!params.encode(buffer.data(), MAX_ENCODED_SIZE_INT, size))
    {
        return fail("Params are not encoded without a mask");
    }
    passed = checkNumber(size, MAX_ENCODED_SIZE_INT, "size without a mask") &&
             passed;
    return checkData(buffer, makeData(params, makeMask(true)),
                     "data without a mask") && passed;
}



/// Check that data is rejected and that the object is not changed. The size
/// can be different from the size of the data.
[[nodiscard]] bool checkRejected(
        const Data& data, int32_t size, const std::string& name)
{
    Data copy{data};
    rapidpixel::LensParams params{makeNumberedParams()};
    if (params.decode(copy.data(), size))
    {
        return fail(name + " is not rejected");
    }
    return checkParams(params, makeNumberedParams(), name);
}



/// Test of the size of the data: nullptr, sizes which are not positive and
/// every truncation of valid data are rejected.
[[nodiscard]] bool decodeSizeTest()
{
    rapidpixel::LensParams params{makeNumberedParams()};
    bool passed{true};
    if (params.decode(nullptr, MAX_ENCODED_SIZE_INT))
    {
        passed = fail("nullptr is not rejected");
    }
    passed = checkParams(params, makeNumberedParams(), "nullptr") && passed;

    TestRandom random{};
    const std::vector<rapidpixel::LensParamsMask> masks{
        makeMask(true), makeMask(false), makeRandomMask(random, 2U)};
    for (const rapidpixel::LensParamsMask& mask : masks)
    {
        const Data full{makeData(params, mask)};
        passed = checkRejected(full, std::numeric_limits<int32_t>::min(),
                               "smallest size") && passed;
        passed = checkRejected(full, -1, "size -1") && passed;
        const size_t fullSize{full.size()};
        for (size_t i{0U}; i < fullSize; ++i)
        {
            // The data is in a buffer of its exact size.
            const Data data(full.begin(),
                            full.begin() + static_cast<std::ptrdiff_t>(i));
            passed = checkRejected(data, static_cast<int32_t>(i),
                                   "size " + std::to_string(i)) && passed;
        }
    }
    return passed;
}



/// Test of the header of the data: every wrong value of the data type byte
/// and of the version bytes and every unused bit of the mask are rejected.
[[nodiscard]] bool decodeHeaderTest()
{
    const Data valid{makeData(makeNumberedParams(), makeMask(true))};
    bool passed{true};
    for (size_t pos{TYPE_POS}; pos < MASK_POS; ++pos)
    {
        for (uint32_t value{0U}; value < BYTE_VALUES_NUMBER; ++value)
        {
            if (value != byteAt(valid, pos))
            {
                Data data{valid};
                data[pos] = static_cast<uint8_t>(value);
                passed = checkRejected(data, MAX_ENCODED_SIZE_INT,
                                       "header byte " + std::to_string(pos) +
                                       " with the value " +
                                       std::to_string(value)) && passed;
            }
        }
    }
    for (uint32_t i{0U}; i < UNUSED_MASK_BITS_NUMBER; ++i)
    {
        Data data{valid};
        data[LAST_MASK_POS] =
            static_cast<uint8_t>(byteAt(valid, LAST_MASK_POS) | (1U << i));
        passed = checkRejected(data, MAX_ENCODED_SIZE_INT,
                               "unused bit " + std::to_string(i)) && passed;
    }
    return passed;
}



/// Test of data which is valid but unusual: bytes behind the last field are
/// ignored, every value of the byte of a flag except 0 is true.
[[nodiscard]] bool unusualDataTest()
{
    const rapidpixel::LensParams params{makeNumberedParams()};
    rapidpixel::LensParams expected{params};
    expected.initString.clear();
    expected.fovPoints.clear();
    Data longData{makeData(params, makeMask(true))};
    longData.resize(MAX_ENCODED_SIZE + EXTRA_BYTES_NUMBER, FILL_BYTE);
    rapidpixel::LensParams decoded{};
    if (!decoded.decode(longData.data(),
                        static_cast<int32_t>(longData.size())))
    {
        return fail("Data with bytes behind it is not decoded");
    }
    bool passed{checkParams(decoded, expected, "data with bytes behind it")};

    rapidpixel::LensParamsMask mask{makeMask(false)};
    mask.isOpen = true;
    Data flagData{makeData(params, mask)};
    for (uint32_t value{0U}; value < BYTE_VALUES_NUMBER; ++value)
    {
        flagData[HEADER_SIZE] = static_cast<uint8_t>(value);
        if (!decoded.decode(flagData.data(),
                            static_cast<int32_t>(flagData.size())))
        {
            return fail("Data with a flag is not decoded");
        }
        if (decoded.isOpen != (value != 0U))
        {
            passed = fail("Wrong flag of the byte " + std::to_string(value));
        }
    }
    return passed;
}



/// Make damaged data from valid data: some bytes are changed and the end is
/// cut, or all bytes are random.
[[nodiscard]] Data makeDamagedData(TestRandom& random)
{
    const uint32_t mode{random.nextNumber(DAMAGE_KINDS_NUMBER)};
    const rapidpixel::LensParams params{makeRandomParams(random)};
    const uint32_t maskLimit{2U + random.nextNumber(4U)};
    Data data{makeData(params, makeRandomMask(random, maskLimit))};
    if (mode == 0U)
    {
        data.resize(static_cast<size_t>(
                random.nextNumber(static_cast<uint32_t>(MAX_ENCODED_SIZE))));
        for (uint8_t& value : data)
        {
            value = static_cast<uint8_t>(random.nextNumber(BYTE_VALUES_NUMBER));
        }
        return data;
    }
    const uint32_t changesNumber{random.nextNumber(4U)};
    for (uint32_t i{0U}; i < changesNumber; ++i)
    {
        // The bytes of the header are changed more often than the values.
        const size_t limit{
            (random.nextNumber(2U) == 0U) ? HEADER_SIZE : data.size()};
        const size_t pos{static_cast<size_t>(
                random.nextNumber(static_cast<uint32_t>(limit)))};
        data[pos] = static_cast<uint8_t>(random.nextNumber(BYTE_VALUES_NUMBER));
    }
    if ((mode % 2U) == 0U)
    {
        data.resize(static_cast<size_t>(
                random.nextNumber(static_cast<uint32_t>(data.size()))));
        data.shrink_to_fit();
    }
    return data;
}



/// Damaged data test: the result of every decoding is compared with the
/// result by the description of the format. Both accepted and rejected data
/// must be met.
[[nodiscard]] bool damagedDataTest()
{
    TestRandom random{};
    int32_t acceptedNumber{0};
    int32_t rejectedNumber{0};
    for (int32_t i{0}; i < DAMAGED_SAMPLES_NUMBER; ++i)
    {
        const std::string name{"sample " + std::to_string(i)};
        Data data{makeDamagedData(random)};
        rapidpixel::LensParams expected{makeNumberedParams()};
        rapidpixel::LensParams found{expected};
        const bool isValid{decodeData(data, expected)};
        const bool isDecoded{
            found.decode(data.data(), static_cast<int32_t>(data.size()))};
        if (isDecoded != isValid)
        {
            return fail(name + ": wrong result of the decoding");
        }
        if (!checkParams(found, expected, name))
        {
            return false;
        }
        if (isDecoded)
        {
            ++acceptedNumber;
        }
        else
        {
            ++rejectedNumber;
        }
    }
    std::cout << "Accepted: " << acceptedNumber << ", rejected: "
              << rejectedNumber << std::endl;

    return (acceptedNumber > 0) && (rejectedNumber > 0);
}



/// Make an encoded command by the description of the format.
[[nodiscard]] Data makeCommand(uint32_t type, int32_t id, float value)
{
    Data data{};
    addByte(data, type);
    addByte(data, MAJOR_VERSION);
    addByte(data, MINOR_VERSION);
    addValue(data, bitCast<uint32_t>(id));
    addValue(data, bitCast<uint32_t>(value));
    return data;
}



/// Decode a command. The initial values of the output show which of them the
/// method changes.
[[nodiscard]] DecodedCommand decodeCommand(uint8_t* data, int32_t size)
{
    DecodedCommand decoded{};
    decoded.result = rapidpixel::Lens::decodeCommand(
            data,
            size,
            decoded.paramId,
            decoded.commandId,
            decoded.value);
    return decoded;
}



/// Compare a decoded command with the expected one.
[[nodiscard]] bool checkCommand(
        const DecodedCommand& found, const DecodedCommand& expected,
        const std::string& name)
{
    bool passed{checkNumber(found.result, expected.result, name + ", result")};
    passed = checkNumber(static_cast<int64_t>(found.paramId),
                         static_cast<int64_t>(expected.paramId),
                         name + ", ID of the param") && passed;
    passed = checkNumber(static_cast<int64_t>(found.commandId),
                         static_cast<int64_t>(expected.commandId),
                         name + ", ID of the command") && passed;
    passed = checkNumber(
            static_cast<int64_t>(bitCast<uint32_t>(found.value)),
            static_cast<int64_t>(bitCast<uint32_t>(expected.value)),
            name + ", bits of the value") && passed;
    return passed;
}



/// Test of the commands: every command with a random argument is encoded and
/// decoded.
[[nodiscard]] bool commandsTest()
{
    TestRandom random{};
    bool passed{true};
    for (int32_t id{1}; id <= COMMANDS_NUMBER; ++id)
    {
        const std::string name{"command " + std::to_string(id)};
        DecodedCommand expected{};
        expected.result = 0;
        expected.commandId = static_cast<rapidpixel::LensCommand>(id);
        expected.value = bitCast<float>(random.nextBits());
        Data data(COMMAND_SIZE, FILL_BYTE);
        int32_t size{SIZE_BEFORE_CALL};
        rapidpixel::Lens::encodeCommand(data.data(), size, expected.commandId,
                                        expected.value);
        passed = checkNumber(size, COMMAND_SIZE_INT, name + ", size") && passed;
        passed = checkData(data,
                           makeCommand(COMMAND_DATA_TYPE, id, expected.value),
                           name) && passed;
        passed = checkCommand(decodeCommand(data.data(), size), expected,
                              name) && passed;
    }

    // The default argument is 0.
    Data data(COMMAND_SIZE, FILL_BYTE);
    int32_t size{0};
    rapidpixel::Lens::encodeCommand(data.data(), size,
                                    rapidpixel::LensCommand::RESTART);
    return checkData(data, makeCommand(COMMAND_DATA_TYPE, RESTART_ID, 0.0f),
                     "command without an argument") && passed;
}



/// Test of the commands which set a param: every param with a random value is
/// encoded and decoded.
[[nodiscard]] bool setParamCommandsTest()
{
    TestRandom random{};
    bool passed{true};
    for (int32_t id{1}; id <= PARAMS_NUMBER; ++id)
    {
        const std::string name{"param " + std::to_string(id)};
        DecodedCommand expected{};
        expected.result = 1;
        expected.paramId = static_cast<rapidpixel::LensParam>(id);
        expected.value = bitCast<float>(random.nextBits());
        Data data(COMMAND_SIZE, FILL_BYTE);
        int32_t size{SIZE_BEFORE_CALL};
        rapidpixel::Lens::encodeSetParamCommand(
                data.data(),
                size,
                expected.paramId,
                expected.value);
        passed = checkNumber(size, COMMAND_SIZE_INT, name + ", size") && passed;
        passed = checkData(data,
                           makeCommand(SET_PARAM_DATA_TYPE, id, expected.value),
                           name) && passed;
        passed = checkCommand(decodeCommand(data.data(), size), expected,
                              name) && passed;
    }

    // The format of a command, written as numbers. The bytes of the version
    // (4 and 4) are changed together with the version.
    Data data(COMMAND_SIZE, FILL_BYTE);
    int32_t size{0};
    rapidpixel::Lens::encodeSetParamCommand(
            data.data(),
            size,
            rapidpixel::LensParam::FOCUS_MODE,
            1.0f);
    const Data expected{
        0x01U,
        0x04U, 0x04U,
        0x07U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x80U, 0x3FU};
    return checkData(data, expected, "documented command") && passed;
}



/// Check that a command is rejected and that the output is not changed.
[[nodiscard]] bool checkCommandRejected(
        const Data& data, int32_t size, const std::string& name)
{
    Data copy{data};
    return checkCommand(decodeCommand(copy.data(), size), DecodedCommand{},
                        name);
}



/// Test of commands which are not valid: nullptr, wrong sizes, wrong header
/// bytes and unknown IDs are rejected.
[[nodiscard]] bool wrongCommandsTest()
{
    const Data command{makeCommand(COMMAND_DATA_TYPE, 1, 1.0f)};
    bool passed{checkCommand(decodeCommand(nullptr, COMMAND_SIZE_INT),
                             DecodedCommand{}, "nullptr")};
    const std::vector<int32_t> badSizes{
        std::numeric_limits<int32_t>::min(), -1, 0, 1, 10, 12, 22,
        std::numeric_limits<int32_t>::max()};
    for (const int32_t size : badSizes)
    {
        passed = checkCommandRejected(command, size,
                                      "size " + std::to_string(size)) &&
                 passed;
    }

    for (size_t pos{TYPE_POS}; pos < ID_POS; ++pos)
    {
        for (uint32_t value{0U}; value < BYTE_VALUES_NUMBER; ++value)
        {
            const bool isValid{
                (value == byteAt(command, pos)) ||
                ((pos == TYPE_POS) && (value == SET_PARAM_DATA_TYPE))};
            if (!isValid)
            {
                Data data{command};
                data[pos] = static_cast<uint8_t>(value);
                passed = checkCommandRejected(
                        data,
                        COMMAND_SIZE_INT,
                        "header byte " + std::to_string(pos) +
                        " with the value " +
                        std::to_string(value)) && passed;
            }
        }
    }
    return passed;
}



/// Test of the IDs of the commands: an ID outside of the enumeration is
/// rejected.
[[nodiscard]] bool wrongIdsTest()
{
    bool passed{true};
    const std::vector<int32_t> badCommands{
        std::numeric_limits<int32_t>::min(), -1, 0, COMMANDS_NUMBER + 1,
        PARAMS_NUMBER, 256, std::numeric_limits<int32_t>::max()};
    for (const int32_t id : badCommands)
    {
        passed = checkCommandRejected(
                makeCommand(COMMAND_DATA_TYPE, id, 1.0f),
                COMMAND_SIZE_INT,
                "command " + std::to_string(id)) &&
                 passed;
    }
    const std::vector<int32_t> badParams{
        std::numeric_limits<int32_t>::min(), -1, 0, PARAMS_NUMBER + 1, 256,
        std::numeric_limits<int32_t>::max()};
    for (const int32_t id : badParams)
    {
        passed = checkCommandRejected(
                makeCommand(SET_PARAM_DATA_TYPE, id, 1.0f),
                COMMAND_SIZE_INT,
                "param " + std::to_string(id)) &&
                 passed;
    }

    // Without a buffer nothing is encoded.
    int32_t size{SIZE_BEFORE_CALL};
    rapidpixel::Lens::encodeCommand(
            nullptr,
            size,
            rapidpixel::LensCommand::RESTART,
            1.0f);
    passed = checkNumber(size, 0, "size of a command in nullptr") && passed;
    size = SIZE_BEFORE_CALL;
    rapidpixel::Lens::encodeSetParamCommand(
            nullptr,
            size,
            rapidpixel::LensParam::ZOOM_POS,
            1.0f);
    passed = checkNumber(size, 0, "size of a param in nullptr") && passed;
    return passed;
}



/// Read params from a JSON document. Returns true if the document is read.
[[nodiscard]] bool readParams(
        const std::string& document, rapidpixel::LensParams& params)
{
    rapidpixel::ConfigReader reader{};
    if (!reader.readFromString(document))
    {
        return false;
    }
    return reader.get(params, "lensParams");
}



/// Get the names of the fields which a JSON document has.
[[nodiscard]] std::vector<std::string> jsonNames()
{
    return std::vector<std::string>{
        "initString", "focusMode", "filterMode", "afRoiX0", "afRoiY0",
        "afRoiX1", "afRoiY1", "zoomHwMaxSpeed", "focusHwMaxSpeed",
        "irisHwMaxSpeed", "zoomHwTeleLimit", "zoomHwWideLimit",
        "focusHwFarLimit", "focusHwNearLimit", "irisHwOpenLimit",
        "irisHwCloseLimit", "afHwSpeed", "focusFactorThreshold",
        "refocusTimeoutSec", "irisMode", "autoAfRoiWidth", "autoAfRoiHeight",
        "autoAfRoiBorder", "afRoiMode", "extenderMode", "stabiliserMode",
        "afRange", "logMode", "type", "custom1", "custom2", "custom3",
        "fovPoints"};
}



/// JSON test: the text of a document with params, and the params which are
/// read from it. The fields which are not in a document have their default
/// values.
[[nodiscard]] bool jsonTest()
{
    const rapidpixel::LensParams params{makeNumberedParams()};
    rapidpixel::ConfigReader writer{};
    std::string document{};
    if (!writer.set(params, "lensParams"))
    {
        return fail("Params are not added to the document");
    }
    if (!writer.writeToString(document))
    {
        return fail("Params are not written");
    }
    const bool passed{checkText(document, JSON_DOCUMENT, "document")};

    std::vector<uint32_t> bits{};
    const std::vector<std::string> names{jsonNames()};
    const std::vector<Field> values{getFields(params)};
    const std::vector<Field> defaults{getFields(rapidpixel::LensParams{})};
    for (size_t i{0U}; i < FIELDS_NUMBER; ++i)
    {
        const bool isInDocument{
            std::find(names.begin(), names.end(), values[i].name) !=
            names.end()};
        bits.push_back(isInDocument ? values[i].bits : defaults[i].bits);
    }
    rapidpixel::LensParams expected{params};
    setFields(expected, bits);
    rapidpixel::LensParams found{params};
    if (!readParams(document, found))
    {
        return fail("Params are not read");
    }
    return checkParams(found, expected, "params from a document") && passed;
}



/// Check that a JSON document is rejected and that the params are not changed.
[[nodiscard]] bool checkDocumentRejected(
        const std::string& document, const std::string& name)
{
    rapidpixel::LensParams params{makeNumberedParams()};
    if (readParams(document, params))
    {
        return fail(name + " is not rejected");
    }
    return checkParams(params, makeNumberedParams(), name);
}



/// Test of JSON documents which are not valid: a field which is missing, a
/// field with a value of another type and other documents are rejected.
[[nodiscard]] bool wrongJsonTest()
{
    bool passed{true};
    const std::vector<std::string> documents{
        "", "{", "[]", R"({"lensParams":5})", R"({"lensParams":{}})",
        R"({"other":{}})"};
    for (const std::string& document : documents)
    {
        passed = checkDocumentRejected(document, "document " + document) &&
                 passed;
    }
    const std::string valid{JSON_DOCUMENT};
    for (const std::string& name : jsonNames())
    {
        const std::string key{"\"" + name + "\":"};
        const size_t pos{valid.find(key)};
        if (pos == std::string::npos)
        {
            return fail("No field " + name);
        }
        std::string missing{valid};
        static_cast<void>(missing.replace(pos, key.size(), "\"other\":"));
        passed = checkDocumentRejected(missing, "document without " + name) &&
                 passed;
        std::string wrong{valid};
        static_cast<void>(
                wrong.replace(pos, key.size(), key + "{},\"other\":"));
        passed = checkDocumentRejected(wrong, "wrong type of " + name) &&
                 passed;
    }
    return passed;
}



/// Lens controller of the tests: it keeps the values which it gets.
class TestLens : public rapidpixel::Lens
{
public:

    /// Keep the init string.
    [[nodiscard]] bool openLens(std::string initString) noexcept override
    {
        m_params.initString = std::move(initString);
        m_params.isOpen = true;
        return true;
    }

    /// Keep the params.
    [[nodiscard]] bool initLens(rapidpixel::LensParams& params) override
    {
        m_params = params;
        m_params.isOpen = true;
        return true;
    }

    /// Reset the open status.
    void closeLens() noexcept override
    {
        m_params.isOpen = false;
    }

    /// Get the open status.
    [[nodiscard]] bool isLensOpen() noexcept override
    {
        return m_params.isOpen;
    }

    /// Get the connection status.
    [[nodiscard]] bool isLensConnected() noexcept override
    {
        return m_params.isConnected;
    }

    /// Keep the ID and the value of a param.
    [[nodiscard]] bool setParam(
            rapidpixel::LensParam id, float value) noexcept override
    {
        m_paramId = id;
        m_value = value;
        return true;
    }

    /// Get the value of the last param.
    [[nodiscard]] float getParam(rapidpixel::LensParam id) noexcept override
    {
        return (id == m_paramId) ? m_value : UNKNOWN_PARAM_VALUE;
    }

    /// Get the params.
    void getParams(rapidpixel::LensParams& params) override
    {
        params = m_params;
    }

    /// Accept the command RESTART and keep its argument.
    [[nodiscard]] bool executeCommand(
            rapidpixel::LensCommand id, float arg = 0.0f) noexcept override
    {
        m_value = arg;
        return id == rapidpixel::LensCommand::RESTART;
    }

    /// Keep the ID of the frame.
    void addVideoFrame(rapidpixel::Frame& frame) noexcept override
    {
        m_params.type = frame.frameId;
    }

    /// Decode a command and execute it.
    [[nodiscard]] bool decodeAndExecuteCommand(
            uint8_t* data, int32_t size) override
    {
        rapidpixel::LensParam paramId{rapidpixel::LensParam::ZOOM_POS};
        rapidpixel::LensCommand commandId{rapidpixel::LensCommand::ZOOM_TELE};
        float value{0.0f};
        const int32_t result{
            decodeCommand(data, size, paramId, commandId, value)};
        if (result == 0)
        {
            return executeCommand(commandId, value);
        }
        if (result == 1)
        {
            return setParam(paramId, value);
        }
        return false;
    }

private:

    /// Params of the lens controller.
    rapidpixel::LensParams m_params{};
    /// ID of the last param.
    rapidpixel::LensParam m_paramId{rapidpixel::LensParam::ZOOM_POS};
    /// Value of the last param or argument of the last command.
    float m_value{0.0f};
};



/// Interface test: the methods of a lens controller are called through a
/// pointer to the class of the interface.
[[nodiscard]] bool interfaceTest()
{
    using rapidpixel::LensCommand;
    using rapidpixel::LensParam;

    const std::unique_ptr<rapidpixel::Lens> lens{std::make_unique<TestLens>()};
    rapidpixel::LensParams params{makeNumberedParams()};
    bool passed{true};
    if (lens->isLensOpen() || lens->isLensConnected())
    {
        passed = fail("Wrong status of a new object");
    }
    if ((!lens->openLens("text")) || (!lens->isLensOpen()))
    {
        passed = fail("The object is not open");
    }
    lens->getParams(params);
    passed = checkText(params.initString, "text", "init string") && passed;

    params = makeNumberedParams();
    if ((!lens->initLens(params)) || (!lens->isLensConnected()))
    {
        passed = fail("The object is not initialized");
    }
    rapidpixel::Frame frame{};
    frame.frameId = FRAME_ID;
    lens->addVideoFrame(frame);
    params.type = FRAME_ID;
    lens->closeLens();
    params.isOpen = false;
    rapidpixel::LensParams found{};
    lens->getParams(found);
    passed = checkParams(found, params, "params of the object") && passed;

    // The value is stored without any arithmetic: it is compared exactly.
    if ((!lens->setParam(LensParam::IRIS_POS, PARAM_VALUE)) ||
        (lens->getParam(LensParam::IRIS_POS) != PARAM_VALUE))
    {
        passed = fail("The param is not set");
    }
    if ((!lens->executeCommand(LensCommand::RESTART)) ||
        (lens->getParam(LensParam::IRIS_POS) != 0.0f))
    {
        passed = fail("The default argument of a command is not 0");
    }
    if (lens->executeCommand(LensCommand::ZOOM_TELE, 1.0f))
    {
        passed = fail("A command is not rejected");
    }
    return passed;
}



/// Test of the commands which an object of the interface decodes and
/// executes.
[[nodiscard]] bool executionTest()
{
    using rapidpixel::LensParam;

    TestLens lens{};
    bool passed{true};
    Data data{makeCommand(SET_PARAM_DATA_TYPE, PARAMS_NUMBER, PARAM_VALUE)};
    // The values are stored without any arithmetic: they are compared exactly.
    if ((!lens.decodeAndExecuteCommand(data.data(), COMMAND_SIZE_INT)) ||
        (lens.getParam(LensParam::CUSTOM_3) != PARAM_VALUE))
    {
        passed = fail("The param is not set by a command");
    }
    data = makeCommand(COMMAND_DATA_TYPE, RESTART_ID, COMMAND_VALUE);
    if ((!lens.decodeAndExecuteCommand(data.data(), COMMAND_SIZE_INT)) ||
        (lens.getParam(LensParam::CUSTOM_3) != COMMAND_VALUE))
    {
        passed = fail("The command is not executed");
    }
    if (lens.decodeAndExecuteCommand(data.data(), 0))
    {
        passed = fail("A command without data is not rejected");
    }

    // Objects of a class of the interface can be copied and moved. The values
    // are stored without any arithmetic: they are compared exactly.
    TestLens copy{lens};
    TestLens moved{std::move(copy)};
    TestLens assigned{};
    assigned = lens;
    if ((moved.getParam(LensParam::CUSTOM_3) != COMMAND_VALUE) ||
        (assigned.getParam(LensParam::CUSTOM_3) != COMMAND_VALUE))
    {
        passed = fail("The object is not copied");
    }
    assigned = TestLens{};
    if (assigned.getParam(LensParam::ZOOM_POS) != 0.0f)
    {
        passed = fail("The object is not assigned");
    }
    return passed;
}



/// Test of the namespace with which the library was released before: its names
/// name the same types.
[[nodiscard]] bool compatibilityTest()
{
    static_assert(std::is_same_v<cr::lens::Lens, rapidpixel::Lens>,
                  "the class must be the same");
    static_assert(
            std::is_same_v<cr::lens::LensCommand, rapidpixel::LensCommand>,
            "the commands must be the same");
    static_assert(std::is_same_v<cr::lens::LensParam, rapidpixel::LensParam>,
                  "the IDs of the params must be the same");
    static_assert(std::is_same_v<cr::lens::LensParamsMask,
                                 rapidpixel::LensParamsMask>,
                  "the mask must be the same");
    const cr::lens::LensParams params{};
    return checkParams(params, rapidpixel::LensParams{},
                       "params of the namespace cr::lens");
}



/// Version test: the string of the class is made of the version numbers.
[[nodiscard]] bool versionTest()
{
    const std::string expected{std::to_string(LENS_MAJOR_VERSION) + "." +
                               std::to_string(LENS_MINOR_VERSION) + "." +
                               std::to_string(LENS_PATCH_VERSION)};
    std::cout << "Version: " << rapidpixel::Lens::getVersion() << std::endl;

    if (!checkText(rapidpixel::Lens::getVersion(), expected,
                   "version of the class"))
    {
        return false;
    }
    return checkText(LENS_VERSION, expected, "text of the version");
}



/// Run all tests. Returns true if all tests passed.
[[nodiscard]] bool runTests()
{
    std::cout << "Test for Lens" << std::endl << std::endl;

    bool passed{true};
    passed = runTest("Copy test", &copyTest) && passed;
    passed = runTest("Default values test", &defaultValuesTest) && passed;
    passed = runTest("Format test", &formatTest) && passed;
    passed = runTest("Single fields test", &singleFieldsTest) && passed;
    passed = runTest("Encode/decode params test", &encodeDecodeTest) && passed;
    passed = runTest("Encode buffer test", &encodeBufferTest) && passed;
    passed = runTest("Decode size test", &decodeSizeTest) && passed;
    passed = runTest("Decode header test", &decodeHeaderTest) && passed;
    passed = runTest("Unusual data test", &unusualDataTest) && passed;
    passed = runTest("Damaged data test", &damagedDataTest) && passed;
    passed = runTest("Commands test", &commandsTest) && passed;
    passed = runTest("Set param commands test", &setParamCommandsTest) &&
             passed;
    passed = runTest("Wrong commands test", &wrongCommandsTest) && passed;
    passed = runTest("Wrong IDs test", &wrongIdsTest) && passed;
    passed = runTest("JSON test", &jsonTest) && passed;
    passed = runTest("Wrong JSON test", &wrongJsonTest) && passed;
    passed = runTest("Interface test", &interfaceTest) && passed;
    passed = runTest("Execution test", &executionTest) && passed;
    passed = runTest("Compatibility test", &compatibilityTest) && passed;
    passed = runTest("Version test", &versionTest) && passed;

    return passed;
}



/// Run the application and report an exception. Returns true if all tests
/// passed.
[[nodiscard]] bool run()
{
    bool passed{false};
    try
    {
        passed = runTests();
    }
    catch (const std::exception& error)
    {
        std::cout << "Exception: " << error.what() << std::endl;
    }
    return passed;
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
