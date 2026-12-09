/*
=============================================================================
tr_vita_perflog.h - Vita per-frame profiling counters

High-resolution per-call timings for the renderer hot paths. The Vita kernel
counter used by vita_prof.h is in microseconds, avoiding the 1 ms quantization
of Sys_Milliseconds(). Logging remains gated by r_vita_perflog.
=============================================================================
*/
#ifndef TR_VITA_PERFLOG_H
#define TR_VITA_PERFLOG_H

#ifdef __vita__

#include <psp2/kernel/processmgr.h>

typedef struct {
    int frames;
    long long us_window;
    int drawSurfList_calls;
    long long us_drawSurfList;
    int drawSurfList_surfs;
    int endSurface_calls;
    long long us_endSurface;
    int stageIter_calls;
    long long us_stageIter;
    int stageIter_total_stages;
    int multitex_draws;
    long long us_multitex;
    int single_draws;
    long long us_single;
    int drawElems_calls;
    long long us_drawElems;
    int drawElems_indexes;
    int computeTC_calls;
    long long us_computeTC;
    int computeColors_calls;
    long long us_computeColors;
    int glBinds;
    int glSelectTextures;
    int glStateChanges;
    int collapse_attempted;
    int collapse_succeeded;
} vitaPerfStats_t;

extern vitaPerfStats_t g_vitaPerf;
extern cvar_t *r_vita_perflog;

/* sceKernelGetProcessTimeLow() is the same microsecond timer used by
 * the existing Vita frame profiler. Unsigned subtraction handles wraparound. */
#define VITA_PERF_T0(name) unsigned int _vp_##name##_t0 = (r_vita_perflog && r_vita_perflog->integer) ? sceKernelGetProcessTimeLow() : 0
#define VITA_PERF_T1_ACCUM(name, field, count_field)                                      \
    do {                                                                                 \
        if (r_vita_perflog && r_vita_perflog->integer) {                                 \
            unsigned int _vp_##name##_t1 = sceKernelGetProcessTimeLow();                 \
            g_vitaPerf.field += (unsigned int)(_vp_##name##_t1 - _vp_##name##_t0);      \
            g_vitaPerf.count_field++;                                                    \
        }                                                                                \
    } while (0)

void VitaPerf_Init(void);
void VitaPerf_PrintMaybe(void);
void VitaPerf_Reset(void);

#endif /* __vita__ */
#endif /* TR_VITA_PERFLOG_H */
