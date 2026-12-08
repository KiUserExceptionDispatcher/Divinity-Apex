#pragma once
#include <dependencies/includes.h>

namespace requests
{
    enum class e_request_type
    {
        read ,
        write ,
        base ,
        cr3 ,
        guarded ,
        mouse
    };

    struct request_header
    {
        e_request_type type;
        void * data;
    };

    struct req_rw
    {
        INT32 process_id;
        UINT64 address;
        void * buffer;
        SIZE_T size;
        BOOLEAN write;
        UINT64 cr3;
    };

    struct req_base
    {
        INT32 process_id;
        UINT64 base;
    };

    struct req_cr3
    {
        INT32 process_id;
        UINT64 cr3;
    };

    struct req_guarded
    {
        UINT64 address;
    };

    struct req_mouse
    {
        LONG dx;
        LONG dy;
        USHORT flags;
    };
}