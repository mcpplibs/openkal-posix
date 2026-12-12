// The operations of this implementation's units that openkal 0.27's general operations dispatch to
// (general.cpp): a release, a stream, an interface's properties. None begins with `kal_', so none is
// part of the surface (clause 9).
#pragma once
#include <openkal.h>

extern "C" {
void okpx_fs_close_dir(kal_dir d);
void okpx_fs_close_file(kal_file f);
kal_stream okpx_fs_stream(kal_file f);
void okpx_process_close(kal_process p);
void okpx_job_close(kal_job j);
void okpx_pipe_close(kal_stream s);
kal_uintptr okpx_random_props(void);
kal_uintptr okpx_time_props(void);
kal_uintptr okpx_process_props(void);
kal_uintptr okpx_task_props(void);
kal_uintptr okpx_exec_props(void);
kal_uintptr okpx_space_props(void);
kal_uintptr okpx_region_props(void);
}
