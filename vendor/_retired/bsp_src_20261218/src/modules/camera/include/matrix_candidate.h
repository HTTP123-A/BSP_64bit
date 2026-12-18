#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>

namespace camera::clean {
struct MatrixRow { float element[4]; };
static_assert(sizeof(MatrixRow)==16);

// PC24 keeps an extended exponent between operations. A float conversion
// suffices in the normal range. Outside it, round the double significand.
inline double round24(double value) {
    const double size = std::fabs(value);
    if (size >= 0x1p-126 && size < 0x1p127) return static_cast<float>(value);
    uint64_t bits;
    std::memcpy(&bits,&value,sizeof bits);
    const unsigned exponent = unsigned((bits >> 52) & 0x7ff);
    if (exponent == 0 || exponent == 0x7ff) return value;
    bits += 0x0fffffffULL + ((bits >> 29) & 1);
    bits &= ~0x1fffffffULL;
    std::memcpy(&value,&bits,sizeof bits);
    return value;
}

template<bool Pc53> inline double rounded(double value) {
    if constexpr (Pc53) return value;
    return round24(value);
}

// Vanilla 0x413920. Keep row and column reads in instruction order for aliases.
template<bool Pc53,bool FloatOps> void multiplyRows(const float* left,float* output,const float* right) {
    MatrixRow columns[4];
    for(unsigned r=0;r<4;++r) {
        MatrixRow row;
        std::memcpy(&row,left+4*r,sizeof row);
        for(unsigned c=0;c<4;++c) {
            MatrixRow& column=columns[c];
            if(r==0)
                for(unsigned k=0;k<4;++k) column.element[k]=right[4*k+c];
            if constexpr (FloatOps) {
                float sum=row.element[0]*column.element[0];
                for(unsigned k=1;k<4;++k) sum+=row.element[k]*column.element[k];
                output[4*r+c]=sum;
                continue;
            }
            double sum=rounded<Pc53>(double(row.element[0])*column.element[0]);
            for(unsigned k=1;k<4;++k) {
                const double term=rounded<Pc53>(double(row.element[k])*column.element[k]);
                sum=rounded<Pc53>(sum+term);
            }
            output[4*r+c]=float(sum);
        }
    }
}

// With operands in this range every term is a multiple of 2^-102
// and the sum of four magnitudes is below 2^59.
inline bool ordinaryMatrix(const float* matrix) {
    for(unsigned i=0;i<16;++i) {
        const float size=std::fabs(matrix[i]);
        if(!(size==0 || (size>=0x1p-28f && size<=0x1p28f))) return false;
    }
    return true;
}

inline bool disjointOrSame(const float* src,const float* dst) {
    const uintptr_t a=reinterpret_cast<uintptr_t>(src), b=reinterpret_cast<uintptr_t>(dst);
    return a==b || (a>b?a-b:b-a)>=16*sizeof(float);
}

template<bool Pc53> void multiply(const float* left,float* output,const float* right) {
    if constexpr (!Pc53) {
        if(disjointOrSame(left,output) && disjointOrSame(right,output) &&
           ordinaryMatrix(left) && ordinaryMatrix(right))
            return multiplyRows<false,true>(left,output,right);
    }
    multiplyRows<Pc53,false>(left,output,right);
}
}
