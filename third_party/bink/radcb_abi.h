#ifndef BINK_RADCB_ABI_H
#define BINK_RADCB_ABI_H

extern "C"
{
#ifdef HALO3_64BIT
    void RADCB_suspend_callback(__UINTPTR_TYPE__, long *);
#else
    void RADCB_suspend_callback(long, long *);
#endif
    bool RADCB_try_to_suspend_callback(unsigned int, long *);
#ifdef HALO3_64BIT
    void RADCB_resume_callback(__UINTPTR_TYPE__, long *);
#else
    void RADCB_resume_callback(long, long *);
#endif
    void RADCB_idle_on_callbacks(void);
}

#endif
