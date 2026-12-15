# the motion kernels carry x64 machine code for fsin / fcos / fyl2x of the chip (BSP.exe uses it): take that branch, not the 32-bit asm
SUBST+=[('entry_x64\\common\\plane_kernel.h',r'#if defined\(_M_IX86\)\ninline float SinF','#if 0   // x64: the machine code below\ninline float SinF'),
 ('entry_x64\\common\\motion_kernel.h',r'#if defined\(_M_IX86\)','#if 0   // x64: the machine code below')]
