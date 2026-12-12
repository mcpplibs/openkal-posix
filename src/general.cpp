// The operations every handle has, and every interface's properties (openkal 0.27): a handle's
// release and its stream dispatched on its kind, an interface's properties on its position, each to
// the unit that implements it. A kind or an interface this implementation does not have answers what
// nothing provided answers: no release, a stream every operation refuses, no property.
#include "general.h"

extern "C" {

void kal_close(kal_handle h) {
    switch (h.kind) {
        case KAL_KIND_DIR:          okpx_fs_close_dir(kal_dir{ h.h }); return;
        case KAL_KIND_FILE:         okpx_fs_close_file(kal_file{ h.h }); return;
        case KAL_KIND_PROCESS:      okpx_process_close(kal_process{ h.h }); return;
        case KAL_KIND_JOB:          okpx_job_close(kal_job{ h.h }); return;
        case KAL_KIND_STREAM_OWNED: okpx_pipe_close(kal_stream{ h.h }); return;
        default: return;   // a borrowed stream, or a kind this implementation does not have
    }
}

kal_stream kal_stream_of(kal_handle h) {
    switch (h.kind) {
        case KAL_KIND_FILE:         return okpx_fs_stream(kal_file{ h.h });
        case KAL_KIND_STREAM:
        case KAL_KIND_STREAM_OWNED: return kal_stream{ h.h };
        default:                    return kal_stream{ ~kal_uintptr{0} };   // every operation on it is invalid
    }
}

kal_uintptr kal_props(kal_u64 iface) {
    if (iface == KAL_IFACE_RANDOM)    return okpx_random_props();
    if (iface == KAL_IFACE_TIME)      return okpx_time_props();
    if (iface == KAL_IFACE_PROCESS)   return okpx_process_props();
    if (iface == KAL_IFACE_TASK)      return okpx_task_props();
    if (iface == KAL_IFACE_EXEC)      return okpx_exec_props();
    if (iface == KAL_IFACE_SPACE)     return okpx_space_props();
    if (iface == KAL_IFACE_REGION)    return okpx_region_props();
    return 0;
}

// The terminal's foreground (openkal 0.26.3, clause 7.20) is not claimed here: KAL_PROCESS_PROP_FOREGROUND
// is clear, so a start never asks for it, and taking it back is refused.
int kal_process_job_foreground(kal_stream, const kal_job*) { return kal_err_not_supported; }

}  // extern "C"
