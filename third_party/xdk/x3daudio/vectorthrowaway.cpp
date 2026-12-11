#include <xtl.h>
#include <math.h>

void SubtractVector(const _D3DVECTOR *a, const _D3DVECTOR *b, _D3DVECTOR *result)
{
    result->x = a->x - b->x;
    result->y = a->y - b->y;
    result->z = a->z - b->z;
}

float Magnitude(const _D3DVECTOR *vector)
{
    double x = vector->x;
    double y = vector->y;
    double z = vector->z;
    double squared_length = x * x + y * y + z * z;
    return (float)sqrt(squared_length);
}

void CrossProduct(const _D3DVECTOR *a, const _D3DVECTOR *b, _D3DVECTOR *result)
{
    const _D3DVECTOR *b_loc = b;
    const _D3DVECTOR *a_loc = a;
    {
        float by = b_loc->y;
        float bz = b_loc->z;
        float ay = a_loc->y;
        result->x = ay * bz - by * (a_loc->z);
    }
    result->y = a_loc->z * b_loc->x - a_loc->x * b_loc->z;
    {
        float bx = b_loc->x;
        float ay = a_loc->y;
        float ax = a_loc->x;
        float by = b_loc->y;
        result->z = by * ax - ay * bx;
    }
}

float DotProduct(const _D3DVECTOR *a, const _D3DVECTOR *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
