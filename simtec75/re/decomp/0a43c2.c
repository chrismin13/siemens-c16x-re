// lib_avg_u16 @ 0a43c2  (20 bytes)

/* (u16 a + u16 b + 1) >> 1 with 17-bit carry */

short lib_avg_u16(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 + param_2;
  if (CARRY2(param_1,param_2)) {
    return (uVar1 >> 1) + 0x8000 + (ushort)(1 < (uVar1 & 1));
  }
  return (uVar1 >> 1) + (ushort)(1 < (uVar1 & 1));
}


/* ---- disassembly ----
0a43c2  mov r4,r12
0a43c4  add r4,r13
0a43c6  jmpr cc_C,0x0a43ce
0a43c8  shr r4,#0x1
0a43ca  addc r4,#0x0
0a43cc  rets
0a43ce  LAB_0a43ce: shr r4,#0x1
0a43d0  addc r4,#0x8000
0a43d4  rets
*/
