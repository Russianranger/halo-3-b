#include <xtl.h>
#include "phys/phys_broadphase.h"
#include "phys/phys_critical_section.h"

phys_broadphase::phys_broadphase()
{
    m_display_lock = 0;
    m_mt_lock.disable_checks();
}

void phys_broadphase::unlock_impl()
{
    m_display_lock->leave();
}

// The lock counterpart of unlockImplementation: hkCriticalSection::enter on the broad phase's section.
extern "C" void broadphase_try_lock(phys_broadphase *phase)
{
    phase->m_display_lock->enter();
}

phys_broadphase::~phys_broadphase()
{
    if (m_display_lock != 0)
    {
        delete m_display_lock;
        m_display_lock = 0;
    }
}

void phys_broadphase::enable_multithreading(int critical_section_spin)
{
    if (!m_display_lock)
    {
        m_display_lock = new phys_critical_section(critical_section_spin);
        m_mt_lock.enable_checks();
    }
}
