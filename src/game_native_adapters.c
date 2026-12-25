#include "game_draft_support.h"
#include "game_draft_signatures.h"
#include "psx_spu.h"

/* Original SDK storage holding the SPU register base */
const uint32 xport_spu_register_pointer_address = 0x80087c48u;

#if defined(_WIN32)
__declspec(dllexport) __declspec(noinline)
#endif
void native_input_override(sint32 enabled, uint32 buttons)
{
    /* Keep the existing host input API callable in optimized native builds */
    xport_input_override(enabled, buttons);
}

static sint32 native_bios_callback(void *context, uint32 address)
{
    if (address == 0x800434acu)
    {
        frame_on_vblank();
        return 1;
    }
#if defined(_DEBUG)
    fprintf(stderr, "TM3 missing BIOS callback: 0x%08x\n", address);
#endif
    draft_unimplemented("BIOS callback adapter");
}

void bind_native_bios_callback(void)
{
    psx_bios_bind_guest_callback_service(native_bios_callback, NULL);
}

uint32 draft_indirect(uint32 target, uint32 argument_count, ...)
{
    if (target == 0x80047394u && argument_count == 0u)
        return serial_timeout_pending();
    if (target == 0x80018B0C && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        uint32 mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80018B0C(vehicle, mode);
    }
    if (target == 0x800328F4 && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        uint32 mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800328F4(vehicle, mode);
    }
    if (target == 0x80032C20 && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032C20(vehicle);
    }
    if (target == 0x80032D5C && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032D5C(vehicle);
    }
    if (target == 0x80032E4C && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032E4C(vehicle);
    }
    if (target == 0x80032EA0 && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        uint32 mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032EA0(vehicle, mode);
    }
    if (target == 0x80032F60 && argument_count == 2)
    {
        return sub_80032F60();
    }
    if (target == 0x8003302C && argument_count == 2)
    {
        return sub_8003302C();
    }
    if (target == 0x80033150 && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80033150(vehicle);
    }
    if (target == 0x8003339C && argument_count == 2)
    {
        va_list arguments;
        va_start(arguments, argument_count);
        uint32 vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        /* the public prefix replaces the firing mode with the current world */
        return sub_800333A4(vehicle, terrain.markers);
    }

    if (target == 0x80030560u && argument_count == 1u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        sub_80030560(object);
        return 0;
    }
    if (target == 0x8002eae0u && argument_count == 1u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8002EAE0(object);
    }
    if (target == 0x80030E34u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, handle;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        handle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80030E34(object, handle);
    }
    if (target == 0x800311F0u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        /* the original wrapper replaces its second argument with zero */
        return sub_800311F0(object);
    }
    if (target == 0x800320F8u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        /* the original wrapper replaces its second argument with zero */
        return sub_800320F8(object);
    }
    if (target == 0x8002e560u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, value;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        value = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8002E560(object, value);
    }
    if (target == 0x800266B4u && (argument_count == 2u || argument_count == 3u))
    {
        va_list arguments;
        uint32 object, variant;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        variant = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800266B4(object, variant);
    }
    if (target == 0x80026554u && argument_count == 3u)
    {
        va_list arguments;
        uint32 object, kind, descriptor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        descriptor = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80026554(object, kind, descriptor);
    }
    if (target == 0x8002647Cu && argument_count == 3u)
    {
        va_list arguments;
        uint32 object, kind, descriptor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        descriptor = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8002647C(object, kind, descriptor);
    }
    if (target == 0x800266D8u && argument_count == 3u)
    {
        va_list arguments;
        uint32 object, variant, descriptor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        variant = va_arg(arguments, uint32);
        descriptor = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800266D8(object, variant, descriptor);
    }
    if (target == 0x80031FE8u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, mode;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80031FE8(object, mode);
    }
    if (target == 0x80031EA8u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80031EA8(object, table, cursor, end, view);
    }
    if (target == 0x80026760 && argument_count == 3)
    {
        va_list arguments;
        uint32 object, kind, position;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        position = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80026760(object, kind, position);
    }
    if (target == 0x8002662Cu && argument_count == 3u)
    {
        va_list arguments;
        uint32 model, kind, node;
        va_start(arguments, argument_count);
        model = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        node = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8002662C(model, kind, node);
    }
    if (target == 0x800265C0u && argument_count == 3u)
    {
        va_list arguments;
        uint32 object, kind, descriptor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        descriptor = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800265C0(object, kind, descriptor);
    }
    if (target == 0x80031DFCu && argument_count == 2u)
    {
        va_list arguments;
        uint32 vehicle, mode;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80031DFC(vehicle, mode);
    }
    if (target == 0x80031210u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, value;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        value = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80031210(object, value);
    }
    if (target == 0x80032B74u && argument_count == 2u)
    {
        va_list arguments;
        uint32 vehicle, mode;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032B74(vehicle, mode);
    }
    if (target == 0x80032AA4u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80032AA4(object, ordering_table, cursor, end, view);
    }
    if (target == 0x800264E8u && argument_count == 3u)
    {
        va_list arguments;
        uint32 object, kind, node;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        kind = va_arg(arguments, uint32);
        node = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800264E8(object, kind, node);
    }
    if (target == 0x800330F8u && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 vehicle;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800330F8(vehicle);
    }
    if (target == 0x80030E80u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, mode;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80030E80(object, mode);
    }
    if (target == 0x80030EA0u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, value;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        value = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80030EA0(object, value);
    }
    if (target == 0x80030EF4u && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, value;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        value = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80030EF4(object, value);
    }
    if (target == 0x8003231Cu && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8003231C(object);
    }
    if (target == 0x800325E0u && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800325E0(object);
    }
    if (target == 0x800324D0u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_800324D0(object, ordering_table, cursor, end, view);
    }
    if (target == 0x800321F4u && argument_count == 2u)
    {
        va_list arguments;
        uint32 vehicle, mode;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800321F4(vehicle, mode);
    }
    if (target == 0x80032720u && argument_count == 2u)
    {
        va_list arguments;
        uint32 vehicle, mode;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032720(vehicle, mode);
    }
    if (target == 0x800317D0u && argument_count == 1u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800317D0(object);
    }
    if (target == 0x80031A10u && argument_count == 1u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80031A10(object);
    }
    if (target == 0x800336B4u && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800336B4(object);
    }
    if (target == 0x80033534u && argument_count == 2u)
    {
        va_list arguments;
        uint32 vehicle, mode;
        va_start(arguments, argument_count);
        vehicle = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80033534(vehicle, mode);
    }
    if (target == 0x8003177Cu && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, mode;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8003177C(object, mode);
    }
    if (target == 0x80032118u && argument_count == 2u)
    {
        va_list arguments;
        uint32 a0, a1;
        va_start(arguments, argument_count);
        a0 = va_arg(arguments, uint32);
        a1 = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80032118(a0, a1);
    }
    if (target == 0x800321CCu && argument_count == 1u)
    {
        va_list arguments;
        uint32 a0;
        va_start(arguments, argument_count);
        a0 = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800321CC(a0);
    }
    if (target == 0x80031CDCu && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80031CDC(object, ordering_table, cursor, end, view);
    }
    if (target == 0x80031104u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80031104(object, ordering_table, cursor, end, view);
    }
    if (target == 0x80030F2Cu && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80030F2C(object, ordering_table, cursor, end, view);
    }
    if (target == 0x800309D4u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_800309D4(object, ordering_table, cursor, end, view);
    }
    if (target == 0x80030AFCu && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *view;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        view = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_80030AFC(object, ordering_table, cursor, end, view);
    }
    if (target == 0x80030A74u && argument_count == 1u)
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80030A74(object);
    }
    if (target == 0x800326CCu && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_800326CC(object);
    }
    if (target == 0x80031C30u && argument_count == 2u)
    {
        va_list arguments;
        uint32 a0, a1;
        va_start(arguments, argument_count);
        a0 = va_arg(arguments, uint32);
        a1 = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80031C30(a0, a1);
    }
    if (target == 0x8002e61cu && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, mode;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8002E61C(object, mode);
    }
    if (target == 0x8002f1c0u && argument_count == 5u)
    {
        va_list arguments;
        uint32 object, *ordering_table, *end;
        MATRIX *matrix;
        uint32 **cursor;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        ordering_table = va_arg(arguments, uint32 *);
        cursor = va_arg(arguments, uint32 **);
        end = va_arg(arguments, uint32 *);
        matrix = va_arg(arguments, MATRIX *);
        va_end(arguments);
        return sub_8002F1C0(object, ordering_table, cursor, end, matrix);
    }
    if (target == 0x80018ab4u && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_80018AB4(object);
    }
    if (target == 0x8003372cu && argument_count == 2u)
    {
        va_list arguments;
        uint32 object, mode;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        mode = va_arg(arguments, uint32);
        va_end(arguments);
        return sub_8003372C(object, mode);
    }
    if (target == 0x8002f880u && (argument_count == 1u || argument_count == 2u))
    {
        va_list arguments;
        uint32 object;
        va_start(arguments, argument_count);
        object = va_arg(arguments, uint32);
        va_end(arguments);
        /* This callback never reads the dispatcher firing mode */
        return sub_8002F880(object);
    }
#if defined(_DEBUG)
    fprintf(stderr, "TM3 missing callback adapter: target=0x%08x arguments=%u\n", target, argument_count);
#endif
    draft_unimplemented("Guest callback adapter");
}

void draft_unimplemented(const char *operation)
{
#if defined(_DEBUG)
    fprintf(stderr, "TM3 unsupported operation: %s\n", operation);
#endif
#if defined(_DEBUG)
    fflush(stderr);
#endif
    abort();
}

uint32 draft_local_address(const void *buffer, uint32 size)
{
    uintptr address = (uintptr)buffer;
    if (address < 0x00200000u || address >= 0x80000000u || !xport_memory_readable(buffer, size))
        draft_unimplemented("Native buffer cannot be represented by the 32-bit address ABI");
    return (uint32)address;
}

uint32 native_pointer_address(const void *buffer)
{
    uintptr address = (uintptr)buffer;
    uintptr dram = (uintptr)DRAM;
    uintptr scratchpad = (uintptr)SCRATCHPAD;
    if (!buffer)
        return 0;
    if (address >= dram && address - dram < sizeof(DRAM))
        return 0x80000000u | (uint32)(address - dram);
    if (address >= scratchpad && address - scratchpad < sizeof(SCRATCHPAD))
        return 0x1f800000u | (uint32)(address - scratchpad);
    return draft_local_address(buffer, 1u);
}

void draft_gte_write_control(uint32 index, uint32 value)
{
    if (index >= 32u)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 missing GTE control write: register=%u value=0x%08x\n", index, value);
#endif
        draft_unimplemented("GTE control write adapter");
    }
    xport_gte_write_control(index, value);
}

void draft_gte_write_data(uint32 index, uint32 value)
{
    xport_gte_write_data(index, value);
}

uint32 draft_gte_read_data(uint32 index)
{
    return xport_gte_read_data(index);
}

void draft_gte_command(uint32 instruction)
{
    if (instruction == 0x00a00428u)
    {
        VECTOR input, output;
        input.vx = (sint32)xport_gte_read_data(9u);
        input.vy = (sint32)xport_gte_read_data(10u);
        input.vz = (sint32)xport_gte_read_data(11u);
        Square0(&input, &output);
        return;
    }
    if (instruction == 0x0190003du || instruction == 0x0198003du)
    {
        SVECTOR input;
        VECTOR output;
        input.vx = (sint16)xport_gte_read_data(9u);
        input.vy = (sint16)xport_gte_read_data(10u);
        input.vz = (sint16)xport_gte_read_data(11u);
        if (instruction == 0x0198003du)
            gte_gpf12(&input, (sint32)xport_gte_read_data(8u), &output);
        else
            gte_gpf0(&input, (sint32)xport_gte_read_data(8u), &output);
        return;
    }
    if (instruction == 0x01a8003eu)
    {
        SVECTOR input;
        VECTOR output;
        input.vx = (sint16)xport_gte_read_data(9u);
        input.vy = (sint16)xport_gte_read_data(10u);
        input.vz = (sint16)xport_gte_read_data(11u);
        gte_gpl12(&input, (sint32)xport_gte_read_data(8u), &output);
        return;
    }
    xport_gte_execute(instruction);
}

static uint32 matrix_register(const MATRIX *matrix, uint32 index)
{
    const sint16 *elements = &matrix->m[0][0];
    if (index == 4u)
        return (uint32)(sint32)elements[8];
    return (uint16)elements[index * 2u] | ((uint32)(uint16)elements[index * 2u + 1u] << 16);
}

uint32 draft_gte_read_control(uint32 index)
{
    PsxGteSnapshot snapshot;
    psx_gte_snapshot(&snapshot);
    if (index < 5u)
        return matrix_register(&snapshot.rotation, index);
    if (index < 8u)
        return (uint32)snapshot.translation[index - 5u];
    if (index < 13u)
        return matrix_register(&snapshot.light, index - 8u);
    if (index < 16u)
        return (uint32)snapshot.back_color[index - 13u];
    if (index < 21u)
        return matrix_register(&snapshot.color, index - 16u);
    if (index < 24u)
        return (uint32)snapshot.far_color[index - 21u];
    switch (index)
    {
        case 24:
            return (uint32)snapshot.ofx;
        case 25:
            return (uint32)snapshot.ofy;
        case 26:
            return (uint32)(sint32)(sint16)snapshot.h;
        case 27:
            return (uint32)(sint32)(sint16)snapshot.dqa;
        case 28:
            return (uint32)snapshot.dqb;
        case 29:
            return (uint32)(sint32)(sint16)snapshot.zsf3;
        case 30:
            return (uint32)(sint32)(sint16)snapshot.zsf4;
        case 31:
            return (uint32)snapshot.flag;
    }
    draft_unimplemented("Invalid GTE control register");
    return 0;
}
