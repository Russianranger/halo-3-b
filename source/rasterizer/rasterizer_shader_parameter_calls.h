#ifndef RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H
#define RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H

union real_vector4d;

extern "C" void render_method_submit_get_extern_constant(long index, real_vector4d *value);

#endif // RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H
