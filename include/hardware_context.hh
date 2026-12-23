#ifndef HARDWARE_CONTEXT_HH
#define HARDWARE_CONTEXT_HH

#include "prelude.h"
#include "hardware_linked_list.hh"

#include <string.h>

struct HardwareCoreState;
struct HardwareInputRepeatParameters;
struct HardwareSpriteBufferParameters;
struct HardwareDisplayState;
struct HardwareSpriteBufferState;
struct HardwareDmaQueue;
struct HardwareLink;
struct HardwareDisplayCommand;
struct HardwareSpriteBufferCommand;
struct HardwareDmaQueueCommand;

// GCC 2.9 command tables have two metadata words before the run and
// destruction callbacks. Preserve the words without guessing their meaning.
struct HardwareDisplayCommandVTable {
    void const * metadata[2];
    u32 (*run)(struct HardwareDisplayCommand *);
    void (*destroy)(struct HardwareDisplayCommand *, u32);
};

struct HardwareSpriteBufferCommandVTable {
    void const * metadata[2];
    u32 (*run)(struct HardwareSpriteBufferCommand *);
    void (*destroy)(struct HardwareSpriteBufferCommand *, u32);
};

struct HardwareDmaQueueCommandVTable {
    void const * metadata[2];
    u32 (*run)(struct HardwareDmaQueueCommand *);
    void (*destroy)(struct HardwareDmaQueueCommand *, u32);
};

#ifdef __cplusplus
#pragma interface "hardware_context.hh"
#endif
struct HardwareContext {
    struct HardwareCoreState * state;
#ifndef __cplusplus
    void ** vtable;
#endif
#ifdef __cplusplus
    HardwareContext();
    HardwareContext(HardwareInputRepeatParameters const & input);
    HardwareContext(HardwareSpriteBufferParameters const & buffer);
    HardwareContext(HardwareInputRepeatParameters const & input,
        HardwareSpriteBufferParameters const & buffer);
    virtual ~HardwareContext();
#endif
};

// Only the existing free native scene initializers install a table directly.
// GCC 2.9 places this vptr immediately after state; normal C++ construction
// and destruction use the compiler's own table. This is an ABI operation,
// not a separate allocation or a substitute scene constructor.
#ifdef __cplusplus
static inline void InstallHardwareContextNativeVTable(HardwareContext * owner,
    void const * table)
{
    memcpy(reinterpret_cast<u8 *>(owner) + sizeof(owner->state), &table, sizeof(table));
}
#endif

#ifdef __cplusplus
#pragma interface "hardware_context_commands.cc"
#endif

struct HardwareDisplayCommand
#ifdef __cplusplus
    : HardwareLinkBase
#endif
{
#ifndef __cplusplus
    struct HardwareLink ** previous_slot;
    struct HardwareLink * next;
    struct HardwareDisplayCommandVTable const * vtable;
#endif
    struct HardwareDisplayState * display;
#ifdef __cplusplus
    virtual bool Run();
    // Command construction is inline in the owning frame operation.
    HardwareDisplayCommand(HardwareDisplayState * state);
#endif
};

struct HardwareSpriteBufferCommand
#ifdef __cplusplus
    : HardwareLinkBase
#endif
{
#ifndef __cplusplus
    struct HardwareLink ** previous_slot;
    struct HardwareLink * next;
    struct HardwareSpriteBufferCommandVTable const * vtable;
#endif
    struct HardwareSpriteBufferState * buffer;
#ifdef __cplusplus
    virtual bool Run();
    HardwareSpriteBufferCommand(HardwareSpriteBufferState * state);
#endif
};

struct HardwareDmaQueueCommand
#ifdef __cplusplus
    : HardwareLinkBase
#endif
{
#ifndef __cplusplus
    struct HardwareLink ** previous_slot;
    struct HardwareLink * next;
    struct HardwareDmaQueueCommandVTable const * vtable;
#endif
    struct HardwareDmaQueue * queue;
#ifdef __cplusplus
    virtual bool Run();
    HardwareDmaQueueCommand(HardwareDmaQueue * state);
#endif
};

EXTERN_C

// Update the shadow's forced-blank bit and enqueue its VBlank upload.
void EnableHardwareForcedBlank(struct HardwareContext * owner);
void DisableHardwareForcedBlank(struct HardwareContext * owner);
void UpdateHardwareFrame(struct HardwareContext * owner);

EXTERN_C_END

#ifdef __cplusplus
#pragma interface "hardware_context.hh"
inline HardwareDisplayCommand::HardwareDisplayCommand(HardwareDisplayState * state)
    : HardwareLinkBase()
{
    display = state;
}

inline HardwareSpriteBufferCommand::HardwareSpriteBufferCommand(HardwareSpriteBufferState * state)
    : HardwareLinkBase()
{
    buffer = state;
}

inline HardwareDmaQueueCommand::HardwareDmaQueueCommand(HardwareDmaQueue * state)
    : HardwareLinkBase()
{
    queue = state;
}
#endif

#include <stdlib.h>
#include "hardware_display_state.hh"
#include "hardware_sprite_buffer.hh"
#include "hardware_input.hh"
#include "hardware_manager.hh"
#include "hardware_dma.hh"

#ifdef __cplusplus
#include "utility/container_algorithms.hh"
#endif

// The queue is grown with malloc in descriptor-sized (0x10-byte) steps.
// Its allocator has no state; the allocated range ends at offset +0x0C.
struct HardwareDmaQueueAllocator {
#ifdef __cplusplus
    HardwareDmaQueueAllocator() {}
    HardwareDmaQueueAllocator(HardwareDmaQueueAllocator const &) {}
#else
    u8 empty_allocator;
#endif
};

struct HardwareDmaQueueAllocation {
    struct HardwareDmaQueueAllocator allocator;
    struct DmaTransferDescriptor * end;
#ifdef __cplusplus
    HardwareDmaQueueAllocation(HardwareDmaQueueAllocator const & value)
        : allocator(value), end(nullptr) {}
#endif
};

struct HardwareDmaQueue {
    struct DmaTransferDescriptor * first;
    struct DmaTransferDescriptor * last;
    struct HardwareDmaQueueAllocation allocation;
#ifdef __cplusplus
private:
    template<bool KeepBuffer>
    void Grow(DmaTransferDescriptor * old_end, u32 count,
        DmaTransferDescriptor const & value);

public:
    void PushBack(DmaTransferDescriptor const & value);

    template<bool KeepBuffer>
    void Append(DmaTransferDescriptor const & value);

    ~HardwareDmaQueue()
    {
        typedef __type_traits<DmaTransferDescriptor>::has_trivial_destructor TrivialDestructor;
        DmaTransferDescriptor * end = last;
        destroy_range_inl(first, end, TrivialDestructor());
        if (first != nullptr)
            free(first);
    }

    bool IsEmpty() const { return first == last; }
    size_t Size() const { return last - first; }

    DmaTransferDescriptor * Erase(DmaTransferDescriptor * begin, DmaTransferDescriptor * end)
    {
        typedef __type_traits<DmaTransferDescriptor>::has_trivial_assignment_operator TrivialAssignment;
        typedef __type_traits<DmaTransferDescriptor>::has_trivial_destructor TrivialDestructor;
        DmaTransferDescriptor * new_end = copy_ptrs_inl(end, last, begin, TrivialAssignment());
        destroy_range_inl(new_end, last, TrivialDestructor());
        last = new_end;
        return begin;
    }

    void Clear() { Erase(first, last); }

    HardwareDmaQueue(HardwareDmaQueueAllocator const & allocator = HardwareDmaQueueAllocator())
        : first(nullptr), last(nullptr), allocation(allocator) {}
#endif
};

// Runtime layout shared by the four HardwareContext constructors and these accessors.
// Unresolved sprite parameters and display fields retain unknown names.
struct HardwareCoreState {
    struct HardwareInputState input;
    struct HardwareDmaQueue dma_queue;
    struct HardwareDisplayState display;
    struct HardwareSpriteBufferState sprite_buffer;
    struct HardwareManagerOwner manager;
    struct HardwareLinkedList links;
#ifdef __cplusplus
    HardwareCoreState(u16 delay, u16 interval, u8 initial_sprite_count, u8 initial_matrix_count)
        : input(delay, interval), dma_queue(), display(),
          sprite_buffer(initial_sprite_count, initial_matrix_count), manager(), links() {}
    HardwareCoreState(u16 delay, u16 interval, HardwareSpriteBufferParameters const & buffer)
        : input(delay, interval), dma_queue(), display(),
          sprite_buffer(buffer.initial_sprite_count, buffer.initial_matrix_count), manager(), links() {}
#endif
};

EXTERN_C

// Several native scene prefixes store the core-state pointer in their first
// word. The ABI accepts that slot, including prefixes not declared as subclasses.
void UpdateHardwareInput(struct HardwareCoreState * const * state_slot);
u32 GetHardwareHeldKeys(struct HardwareCoreState * const * state_slot);
// The halfword input field is returned zero-extended in the ARM ABI word.
u32 GetHardwarePressedKeys(struct HardwareCoreState * const * state_slot);
// The native repeated-key mask also returns a zero-extended ABI word.
u32 GetHardwareRepeatedKeys(struct HardwareCoreState * const * state_slot);
struct HardwareCoreState * GetHardwareCoreState(struct HardwareCoreState * const * state_slot);

void SetHardwareRepeatDelay(struct HardwareCoreState * const * state_slot, u16 value);
void SetHardwareRepeatInterval(struct HardwareCoreState * const * state_slot, u16 value);
u16 GetHardwareRepeatDelay(struct HardwareCoreState * const * state_slot);
u16 GetHardwareRepeatInterval(struct HardwareCoreState * const * state_slot);
struct HardwareDmaQueue * GetHardwareDmaQueue(struct HardwareCoreState * const * state_slot);
struct HardwareDisplayState * GetHardwareDisplayState(struct HardwareCoreState * const * state_slot);
struct HardwareSpriteBufferState * GetHardwareSpriteBuffer(struct HardwareCoreState * const * state_slot);
// Independent native entries return the same members as the three getters
// above. No caller establishes a distinct contract such as a const overload.
struct HardwareDmaQueue * GetHardwareDmaQueue_2(struct HardwareCoreState * const * state_slot);
struct HardwareDisplayState * GetHardwareDisplayState_2(struct HardwareCoreState * const * state_slot);
struct HardwareSpriteBufferState * GetHardwareSpriteBuffer_2(struct HardwareCoreState * const * state_slot);
struct HardwareLinkedList * GetHardwareCommandList(struct HardwareCoreState * const * state_slot);
struct HardwareInterruptList * GetHardwareInterruptList(struct HardwareCoreState * const * state_slot);
// The retail binary likewise retains a second entry for each list.
struct HardwareLinkedList * GetHardwareCommandList_2(struct HardwareCoreState * const * state_slot);
struct HardwareInterruptList * GetHardwareInterruptList_2(struct HardwareCoreState * const * state_slot);

EXTERN_C_END

#endif // HARDWARE_CONTEXT_HH
