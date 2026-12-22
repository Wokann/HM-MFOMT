#ifndef SCROLL_BUFFER_UPLOAD_HH
#define SCROLL_BUFFER_UPLOAD_HH

#include "hardware_linked_list.hh"

#pragma interface "scroll_buffer_upload.hh"
struct ScrollBufferUploadCommand : HardwareLinkBase {
    ScrollBufferUploadCommand() {}
    virtual ~ScrollBufferUploadCommand();
    virtual bool Run();

    void SetTransfers(void const * first, void * target, u32 bytes,
        void const * second, void * other_target, u32 other_bytes);

    void const * first_source;
    void * first_destination;
    u32 first_bytes;
    void const * second_source;
    void * second_destination;
    u32 second_bytes;
};


#endif
