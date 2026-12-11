#include <xtl.h>

#include "phys/phys_semaphore.h"

phys_semaphore::phys_semaphore(int semaphore_initial_count, int sem_max_cnt)
{
    m_semaphore = CreateSemaphoreA(0, semaphore_initial_count, sem_max_cnt, 0);
}

phys_semaphore::~phys_semaphore()
{
    CloseHandle(m_semaphore);
}

void phys_semaphore::acquire_semaphore()
{
    WaitForSingleObject(m_semaphore, INFINITE);
}

void phys_semaphore::release(int count)
{
    ReleaseSemaphore(m_semaphore, count, 0);
}
