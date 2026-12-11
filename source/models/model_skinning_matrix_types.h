#ifndef MODELS_MODEL_SKINNING_MATRIX_TYPES_H
#define MODELS_MODEL_SKINNING_MATRIX_TYPES_H

struct s_model_skinning_matrix
{
    float rows[3][4];
};

static_assert(sizeof(s_model_skinning_matrix) == 0x30, "model_skinning_matrix_size");

#endif // MODELS_MODEL_SKINNING_MATRIX_TYPES_H
