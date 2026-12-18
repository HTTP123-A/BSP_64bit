#pragma once
#include "matrix_candidate.h"
namespace camera::clean {
// Vanilla 0xB63B30 uses a forward dword copy and reads through overlapping views.
template<bool Pc53> void affineInverse(float* dst, const float* src) {
    for (unsigned i=0; i<16; ++i) dst[i]=src[i];
    float norm[3];
    for (unsigned row=0; row<3; ++row) {
        float squares[3];
        for (unsigned col=0; col<3; ++col) {
            const double value=src[4*row+col];
            squares[col]=float(rounded<Pc53>(value*value));
        }
        const double xy=rounded<Pc53>(double(squares[0])+squares[1]);
        norm[row]=float(rounded<Pc53>(xy+squares[2]));
    }
    for (unsigned row=0; row<3; ++row)
        for (unsigned col=0; col<3; ++col)
            dst[4*col+row]=float(rounded<Pc53>(double(src[4*row+col])/norm[row]));
    const MatrixRow translation={{dst[12],dst[13],dst[14],dst[15]}};
    for (unsigned col=0; col<3; ++col) {
        double sum=rounded<Pc53>(double(translation.element[0])*dst[col]);
        for (unsigned row=1; row<3; ++row)
            sum=rounded<Pc53>(sum+rounded<Pc53>(double(translation.element[row])*dst[4*row+col]));
        dst[12+col]=-0.0f-float(sum);
    }
}
}
