#include "phys/phys_stack_tracer.h"
void phys_stack_tracer::dump_stack_trace(const unsigned long *trace, int count, void (*print)(const char *, void *),
                                         void *context)
{
    print("No stack trace available", context);
}
int phys_stack_tracer::get_stack_trace(unsigned long *trace, int capacity)
{
    return 0;
}
phys_stack_tracer::phys_stack_tracer() {}
phys_stack_tracer::~phys_stack_tracer() {}
