#include "phys/phys_chain_schemas.h"
#include "phys/phys_chain_schema_types.h"

extern "C" phys_1lin2ang_jacobian *phys_stiff_spring_chain_get_jacobians(phys_schema *jacobian_schema)
{
    return phys_stiff_spring_chain_schema::get_jacobians(jacobian_schema);
}
extern "C" phys_1lin2ang_jacobian *phys_ball_socket_chain_get_jacobians(phys_schema *jacobian_schema)
{
    return phys_ball_socket_chain_schema::get_jacobians(jacobian_schema);
}
extern "C" phys_1lin2ang_jacobian *phys_powered_chain_get_lin_jacobians(phys_schema *jacobian_schema)
{
    return phys_powered_chain_schema::get_lin_jacobians(jacobian_schema);
}
extern "C" phys_2ang_jacobian *phys_powered_chain_get_ang_jacobians(phys_schema *jacobian_schema,
                                                                    int solver_constraint_count)
{
    return phys_powered_chain_schema::get_ang_jacobians(jacobian_schema, solver_constraint_count);
}
