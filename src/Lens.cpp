#include "Lens.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <new>
#include <string>
#include <type_traits>
#include <utility>
#include "LensVersion.h"



namespace
{
// The encoded data stores a float field as the 4 bytes of its IEEE 754 single
// precision value.
static_assert(sizeof(float) == sizeof(uint32_t), "float must be 4 bytes");
static_assert(std::numeric_limits<float>::is_iec559,
              "float must be an IEEE 754 type");

/// Number of bits in a byte.
constexpr uint32_t BITS_IN_BYTE{8U};
/// Bits of one byte in a larger value.
constexpr uint32_t BYTE_MASK{0xFFU};

/// Data type byte of an encoded command.
constexpr uint32_t COMMAND_DATA_TYPE{0x00U};
/// Data type byte of an encoded command which sets a param.
constexpr uint32_t SET_PARAM_DATA_TYPE{0x01U};
/// Data type byte of the encoded params.
constexpr uint32_t PARAMS_DATA_TYPE{0x02U};
/// Major version of the format of the encoded data. The version of the format
/// is not the version of the library: it is increased only if the bytes of the
/// encoded data change, because the decoder accepts no other version.
constexpr uint32_t DATA_MAJOR_VERSION{4U};
/// Minor version of the format of the encoded data.
constexpr uint32_t DATA_MINOR_VERSION{4U};

/// Position of the data type byte in the encoded data.
constexpr size_t TYPE_POS{0U};
/// Position of the major version byte in the encoded data.
constexpr size_t MAJOR_POS{1U};
/// Position of the minor version byte in the encoded data.
constexpr size_t MINOR_POS{2U};
/// Size of an integer or a float value in the encoded data, bytes.
constexpr size_t VALUE_SIZE{4U};
/// Size of a boolean value in the encoded data, bytes.
constexpr size_t FLAG_SIZE{1U};

/// Position of the mask of the fields in the encoded params (one bit per
/// field, the first field is the most significant bit of the first byte).
constexpr size_t MASK_POS{3U};
/// Size of the mask of the fields, bytes.
constexpr size_t MASK_SIZE{7U};
/// Number of bits in the mask of the fields.
constexpr size_t MASK_BITS{MASK_SIZE * BITS_IN_BYTE};
/// Size of the header of the encoded params: data type, version and mask.
constexpr size_t HEADER_SIZE{MASK_POS + MASK_SIZE};
/// Number of boolean fields in the encoded params.
constexpr size_t FLAGS_NUMBER{3U};
/// Number of integer and float fields in the encoded params.
constexpr size_t VALUES_NUMBER{47U};
/// Number of fields in the encoded params.
constexpr size_t FIELDS_NUMBER{FLAGS_NUMBER + VALUES_NUMBER};
static_assert(sizeof(rapidpixel::LensParamsMask) == FIELDS_NUMBER,
              "the mask structure must have one flag for every field");
/// Largest size of the encoded params (all fields encoded), bytes.
constexpr size_t MAX_SIZE{HEADER_SIZE + (FLAGS_NUMBER * FLAG_SIZE) +
                          (VALUES_NUMBER * VALUE_SIZE)};
/// Smallest size of the buffer which the documentation of encode(...) gives.
constexpr size_t DOCUMENTED_BUFFER_SIZE{201U};
static_assert(MAX_SIZE == DOCUMENTED_BUFFER_SIZE,
              "the documented size of the buffer is wrong");

/// Bit of the first field in the mask of the fields.
constexpr uint64_t FIRST_FIELD_BIT{uint64_t{1U} << (MASK_BITS - 1U)};
/// Bits of the mask which do not belong to a field: the last bits of the last
/// byte.
constexpr uint64_t UNUSED_FIELD_BITS{
    (uint64_t{1U} << (MASK_BITS - FIELDS_NUMBER)) - 1U};

/// Position of the ID in an encoded command.
constexpr size_t ID_POS{3U};
/// Position of the value of a param or of the argument of a command in an
/// encoded command.
constexpr size_t VALUE_POS{7U};
/// Size of an encoded command: data type, version, ID and value.
constexpr size_t COMMAND_SIZE{VALUE_POS + VALUE_SIZE};
/// Size of an encoded command which the documentation gives.
constexpr size_t DOCUMENTED_COMMAND_SIZE{11U};
static_assert(COMMAND_SIZE == DOCUMENTED_COMMAND_SIZE,
              "the documented size of a command is wrong");

/// The first ID of the commands.
constexpr int32_t FIRST_COMMAND_ID{
    static_cast<int32_t>(rapidpixel::LensCommand::ZOOM_TELE)};
/// The last ID of the commands.
constexpr int32_t LAST_COMMAND_ID{
    static_cast<int32_t>(rapidpixel::LensCommand::DETECT_HW_RANGES)};
/// The first ID of the params.
constexpr int32_t FIRST_PARAM_ID{
    static_cast<int32_t>(rapidpixel::LensParam::ZOOM_POS)};
/// The last ID of the params.
constexpr int32_t LAST_PARAM_ID{
    static_cast<int32_t>(rapidpixel::LensParam::CUSTOM_3)};

/// Result of decodeCommand(...): a command is decoded.
constexpr int32_t COMMAND_RESULT{0};
/// Result of decodeCommand(...): a command which sets a param is decoded.
constexpr int32_t SET_PARAM_RESULT{1};
/// Result of decodeCommand(...): the data is not valid.
constexpr int32_t ERROR_RESULT{-1};
/// True if a type has the fields of the params: it is the structure of the
/// params or the structure of the mask.
template <class Type>
constexpr bool HAS_FIELDS{
    std::is_same_v<const Type, const rapidpixel::LensParams> ||
    std::is_same_v<const Type, const rapidpixel::LensParamsMask>};



/// Copy the bytes of a value into a value of another type of the same size:
/// the conversion between a number and its bits. It is the only function of
/// the library with reinterpret_cast: a pointer to std::byte may point to the
/// bytes of any object.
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



/// Get a byte of the data as a 32-bit value. The position must be inside the
/// data.
[[nodiscard]] uint32_t loadByte(const uint8_t* data, size_t pos) noexcept
{
    return static_cast<uint32_t>(data[pos]);
}



/// Get a 32-bit value stored in the data as 4 bytes, the least significant
/// byte first. The 4 bytes from the position must be inside the data.
[[nodiscard]] uint32_t loadValue(const uint8_t* data, size_t pos) noexcept
{
    return loadByte(data, pos) |
           (loadByte(data, pos + 1U) << BITS_IN_BYTE) |
           (loadByte(data, pos + 2U) << (2U * BITS_IN_BYTE)) |
           (loadByte(data, pos + 3U) << (3U * BITS_IN_BYTE));
}



/// Get the mask of the fields from the encoded params: the first byte is the
/// most significant byte of the mask. The header must be inside the data.
[[nodiscard]] uint64_t loadMask(const uint8_t* data) noexcept
{
    uint64_t mask{0U};
    for (size_t i{0U}; i < MASK_SIZE; ++i)
    {
        mask = (mask << BITS_IN_BYTE) | loadByte(data, MASK_POS + i);
    }
    return mask;
}



/// Check if the encoded data has the version of the format. The 3 bytes of
/// the data type and of the version must be inside the data.
[[nodiscard]] bool hasFormatVersion(const uint8_t* data) noexcept
{
    return (loadByte(data, MAJOR_POS) == DATA_MAJOR_VERSION) &&
           (loadByte(data, MINOR_POS) == DATA_MINOR_VERSION);
}



/// Store the least significant byte of a 32-bit value in the data. The
/// position must be inside the data.
void storeByte(uint8_t* data, size_t pos, uint32_t value) noexcept
{
    data[pos] = static_cast<uint8_t>(value & BYTE_MASK);
}



/// Store a 32-bit value in the data as 4 bytes, the least significant byte
/// first. The 4 bytes from the position must be inside the data.
void storeValue(uint8_t* data, size_t pos, uint32_t value) noexcept
{
    storeByte(data, pos, value);
    storeByte(data, pos + 1U, value >> BITS_IN_BYTE);
    storeByte(data, pos + 2U, value >> (2U * BITS_IN_BYTE));
    storeByte(data, pos + 3U, value >> (3U * BITS_IN_BYTE));
}



/// Store the mask of the fields in the encoded params. The header must be
/// inside the data.
void storeMask(uint8_t* data, uint64_t mask) noexcept
{
    uint64_t rest{mask};
    for (size_t i{MASK_SIZE}; i > 0U; --i)
    {
        storeByte(data, (MASK_POS + i) - 1U,
                  static_cast<uint32_t>(rest & BYTE_MASK));
        rest >>= BITS_IN_BYTE;
    }
}



/// Store the data type and the version of the library in the encoded data.
/// The 3 bytes must be inside the data.
void storeType(uint8_t* data, uint32_t dataType) noexcept
{
    storeByte(data, TYPE_POS, dataType);
    storeByte(data, MAJOR_POS, DATA_MAJOR_VERSION);
    storeByte(data, MINOR_POS, DATA_MINOR_VERSION);
}



/// Store a command. The buffer must hold COMMAND_SIZE bytes.
void storeCommand(
        uint8_t* data, uint32_t dataType, int32_t id, float value) noexcept
{
    storeType(data, dataType);
    storeValue(data, ID_POS, bitCast<uint32_t>(id));
    storeValue(data, VALUE_POS, bitCast<uint32_t>(value));
}



/// Check if a number is an ID of a command.
[[nodiscard]] bool isCommandId(int32_t id) noexcept
{
    return (id >= FIRST_COMMAND_ID) && (id <= LAST_COMMAND_ID);
}



/// Check if a number is an ID of a param.
[[nodiscard]] bool isParamId(int32_t id) noexcept
{
    return (id >= FIRST_PARAM_ID) && (id <= LAST_PARAM_ID);
}



/// Call visitor.visit(...) for every field of the params in the order of the
/// encoded data, which is the order of the bits of the mask. The visitor must
/// have a method visit(...) for the type of every field. The mask structure
/// has the fields with the same names, so the same list gives its flags. The
/// encoder, the decoder and the reader of the mask use this one list: their
/// order of the fields cannot differ.
template <class Fields, class Visitor>
void visitFields(Fields& fields, Visitor& visitor)
{
    static_assert(HAS_FIELDS<Fields>, "type must be the params or the mask");
    visitor.visit(fields.zoomPos);
    visitor.visit(fields.zoomHwPos);
    visitor.visit(fields.focusPos);
    visitor.visit(fields.focusHwPos);
    visitor.visit(fields.irisPos);
    visitor.visit(fields.irisHwPos);
    visitor.visit(fields.focusMode);
    visitor.visit(fields.filterMode);
    visitor.visit(fields.afRoiX0);
    visitor.visit(fields.afRoiY0);
    visitor.visit(fields.afRoiX1);
    visitor.visit(fields.afRoiY1);
    visitor.visit(fields.zoomSpeed);
    visitor.visit(fields.zoomHwSpeed);
    visitor.visit(fields.zoomHwMaxSpeed);
    visitor.visit(fields.focusSpeed);
    visitor.visit(fields.focusHwSpeed);
    visitor.visit(fields.focusHwMaxSpeed);
    visitor.visit(fields.irisSpeed);
    visitor.visit(fields.irisHwSpeed);
    visitor.visit(fields.irisHwMaxSpeed);
    visitor.visit(fields.zoomHwTeleLimit);
    visitor.visit(fields.zoomHwWideLimit);
    visitor.visit(fields.focusHwFarLimit);
    visitor.visit(fields.focusHwNearLimit);
    visitor.visit(fields.irisHwOpenLimit);
    visitor.visit(fields.irisHwCloseLimit);
    visitor.visit(fields.focusFactor);
    visitor.visit(fields.isConnected);
    visitor.visit(fields.afHwSpeed);
    visitor.visit(fields.focusFactorThreshold);
    visitor.visit(fields.refocusTimeoutSec);
    visitor.visit(fields.afIsActive);
    visitor.visit(fields.irisMode);
    visitor.visit(fields.autoAfRoiWidth);
    visitor.visit(fields.autoAfRoiHeight);
    visitor.visit(fields.autoAfRoiBorder);
    visitor.visit(fields.afRoiMode);
    visitor.visit(fields.extenderMode);
    visitor.visit(fields.stabiliserMode);
    visitor.visit(fields.afRange);
    visitor.visit(fields.xFovDeg);
    visitor.visit(fields.yFovDeg);
    visitor.visit(fields.logMode);
    visitor.visit(fields.temperature);
    visitor.visit(fields.isOpen);
    visitor.visit(fields.type);
    visitor.visit(fields.custom1);
    visitor.visit(fields.custom2);
    visitor.visit(fields.custom3);
}



/// Reader of a mask structure: collects the flags as the bits of the mask of
/// the encoded params.
class MaskReader
{
public:

    /// Add the flag of the next field.
    void visit(bool flag) noexcept
    {
        if (flag)
        {
            m_mask |= m_bit;
        }
        m_bit >>= 1U;
    }

    /// Get the bits of the mask.
    [[nodiscard]] uint64_t mask() const noexcept
    {
        return m_mask;
    }

private:

    /// Bits of the fields which were added with true flag.
    uint64_t m_mask{0U};
    /// Bit of the next field.
    uint64_t m_bit{FIRST_FIELD_BIT};
};



/// Encoder of the fields. A field is written if its bit of the mask is set.
/// The buffer must hold MAX_SIZE bytes: a write cannot leave the buffer with
/// any mask.
class FieldEncoder
{
public:

    /// Constructor. data: buffer of at least MAX_SIZE bytes, mask: bits of
    /// the fields to encode.
    FieldEncoder(uint8_t* data, uint64_t mask) noexcept
        : m_data{data}, m_mask{mask}
    {
    }

    /// Encode a boolean field: one byte, 0 or 1.
    void visit(bool value) noexcept
    {
        if (isNextSelected())
        {
            storeByte(m_data, m_pos, value ? 1U : 0U);
            m_pos += FLAG_SIZE;
        }
    }

    /// Encode an integer field: 4 bytes of the two's complement value.
    void visit(int32_t value) noexcept
    {
        if (isNextSelected())
        {
            storeValue(m_data, m_pos, bitCast<uint32_t>(value));
            m_pos += VALUE_SIZE;
        }
    }

    /// Encode a float field: 4 bytes of the IEEE 754 value.
    void visit(float value) noexcept
    {
        if (isNextSelected())
        {
            storeValue(m_data, m_pos, bitCast<uint32_t>(value));
            m_pos += VALUE_SIZE;
        }
    }

    /// Get the size of the encoded data: the header and the written fields.
    [[nodiscard]] size_t size() const noexcept
    {
        return m_pos;
    }

private:

    /// Check if the next field is selected by the mask and go to its bit.
    [[nodiscard]] bool isNextSelected() noexcept
    {
        const bool selected{(m_mask & m_bit) != 0U};
        m_bit >>= 1U;
        return selected;
    }

    /// Output buffer.
    uint8_t* m_data;
    /// Bits of the fields to encode.
    uint64_t m_mask;
    /// Bit of the next field.
    uint64_t m_bit{FIRST_FIELD_BIT};
    /// Position of the next field in the buffer.
    size_t m_pos{HEADER_SIZE};
};



/// Decoder of the fields. A field which is not selected by the mask is set
/// to zero. Every field is read only after the check that its bytes are
/// inside the data.
class FieldDecoder
{
public:

    /// Constructor. data: encoded params, size: size of the data (at least
    /// HEADER_SIZE bytes), mask: bits of the fields which are in the data.
    FieldDecoder(const uint8_t* data, size_t size, uint64_t mask) noexcept
        : m_data{data}, m_size{size}, m_mask{mask}
    {
    }

    /// Decode a boolean field. Any non-zero byte is true.
    void visit(bool& value) noexcept
    {
        value = false;
        if (isNextPresent(FLAG_SIZE))
        {
            value = loadByte(m_data, m_pos) != 0U;
            m_pos += FLAG_SIZE;
        }
    }

    /// Decode an integer field.
    void visit(int32_t& value) noexcept
    {
        value = 0;
        if (isNextPresent(VALUE_SIZE))
        {
            value = bitCast<int32_t>(loadValue(m_data, m_pos));
            m_pos += VALUE_SIZE;
        }
    }

    /// Decode a float field.
    void visit(float& value) noexcept
    {
        value = 0.0f;
        if (isNextPresent(VALUE_SIZE))
        {
            value = bitCast<float>(loadValue(m_data, m_pos));
            m_pos += VALUE_SIZE;
        }
    }

    /// Check the result: true if a selected field was not inside the data.
    [[nodiscard]] bool isFailed() const noexcept
    {
        return m_failed;
    }

private:

    /// Go to the bit of the next field and check if the field can be read:
    /// it is selected by the mask and its bytes are inside the data. A
    /// selected field outside the data makes the decoding failed.
    [[nodiscard]] bool isNextPresent(size_t fieldSize) noexcept
    {
        const bool selected{(m_mask & m_bit) != 0U};
        m_bit >>= 1U;
        if ((!selected) || m_failed)
        {
            return false;
        }

        // m_pos never exceeds m_size, so the difference does not wrap.
        if ((m_size - m_pos) < fieldSize)
        {
            m_failed = true;
            return false;
        }

        return true;
    }

    /// Encoded params.
    const uint8_t* m_data;
    /// Size of the encoded params, bytes.
    size_t m_size;
    /// Bits of the fields which are in the data.
    uint64_t m_mask;
    /// Bit of the next field.
    uint64_t m_bit{FIRST_FIELD_BIT};
    /// Position of the next field in the data.
    size_t m_pos{HEADER_SIZE};
    /// Flag: a selected field was not inside the data.
    bool m_failed{false};
};
}



bool rapidpixel::LensParams::encode(
        uint8_t* data, int32_t bufferSize, int32_t& size,
        rapidpixel::LensParamsMask* mask) const
{
    // Check the buffer: it must hold all fields, so the check does not depend
    // on the mask and the encoder cannot leave the buffer.
    size = 0;
    if ((data == nullptr) || (bufferSize < static_cast<int32_t>(MAX_SIZE)))
    {
        return false;
    }

    // Read the mask. Without the mask all fields are encoded.
    const rapidpixel::LensParamsMask allFields{};
    MaskReader maskReader{};
    visitFields((mask != nullptr) ? *mask : allFields, maskReader);

    // Encode the header: data type, version and mask.
    storeType(data, PARAMS_DATA_TYPE);
    storeMask(data, maskReader.mask());

    // Encode the fields selected by the mask.
    FieldEncoder encoder{data, maskReader.mask()};
    visitFields(*this, encoder);
    // The encoder writes at most MAX_SIZE bytes: the size fits in int32_t.
    size = static_cast<int32_t>(encoder.size());

    return true;
}



bool rapidpixel::LensParams::decode(uint8_t* data, int32_t dataSize)
{
    // Check the pointer and the size: the header must be complete.
    if ((data == nullptr) || (dataSize < static_cast<int32_t>(HEADER_SIZE)))
    {
        return false;
    }

    // Check the data type and the version.
    if ((loadByte(data, TYPE_POS) != PARAMS_DATA_TYPE) ||
        (!hasFormatVersion(data)))
    {
        return false;
    }

    // Check the bits of the mask which do not belong to a field: a set bit
    // means a field which this version of the library does not know, so the
    // layout of the data is unknown.
    const uint64_t mask{loadMask(data)};
    if ((mask & UNUSED_FIELD_BITS) != 0U)
    {
        return false;
    }

    // Decode into a temporary object: this object is changed only if the
    // whole data is valid. The strings of the temporary object need memory:
    // a failed allocation is reported as a failure of the decoding.
    try
    {
        LensParams result{};
        FieldDecoder decoder{data, static_cast<size_t>(dataSize), mask};
        visitFields(result, decoder);
        if (decoder.isFailed())
        {
            return false;
        }

        // The fields which are not encoded are empty.
        result.initString.clear();
        *this = std::move(result);
    }
    catch (const std::bad_alloc&)
    {
        return false;
    }

    return true;
}



std::string rapidpixel::Lens::getVersion()
{
    return std::string{LENS_VERSION};
}



void rapidpixel::Lens::encodeSetParamCommand(
        uint8_t* data, int32_t& size, rapidpixel::LensParam id, float value)
{
    size = 0;
    if (data == nullptr)
    {
        return;
    }

    storeCommand(data, SET_PARAM_DATA_TYPE, static_cast<int32_t>(id), value);
    size = static_cast<int32_t>(COMMAND_SIZE);
}



void rapidpixel::Lens::encodeCommand(
        uint8_t* data, int32_t& size, rapidpixel::LensCommand id, float arg)
{
    size = 0;
    if (data == nullptr)
    {
        return;
    }

    storeCommand(data, COMMAND_DATA_TYPE, static_cast<int32_t>(id), arg);
    size = static_cast<int32_t>(COMMAND_SIZE);
}



int32_t rapidpixel::Lens::decodeCommand(
        uint8_t* data, int32_t size, rapidpixel::LensParam& paramId,
        rapidpixel::LensCommand& commandId, float& value)
{
    // Check the pointer, the size (it is fixed) and the version.
    if ((data == nullptr) || (size != static_cast<int32_t>(COMMAND_SIZE)) ||
        (!hasFormatVersion(data)))
    {
        return ERROR_RESULT;
    }

    // Check the data type and the ID before the output arguments are changed:
    // a number which is not an ID must not reach a lens controller.
    const uint32_t dataType{loadByte(data, TYPE_POS)};
    const int32_t id{bitCast<int32_t>(loadValue(data, ID_POS))};
    int32_t result{ERROR_RESULT};
    if ((dataType == COMMAND_DATA_TYPE) && isCommandId(id))
    {
        commandId = static_cast<LensCommand>(id);
        result = COMMAND_RESULT;
    }
    else if ((dataType == SET_PARAM_DATA_TYPE) && isParamId(id))
    {
        paramId = static_cast<LensParam>(id);
        result = SET_PARAM_RESULT;
    }
    else
    {
        // The data is not a command of this library.
        return ERROR_RESULT;
    }

    value = bitCast<float>(loadValue(data, VALUE_POS));

    return result;
}
