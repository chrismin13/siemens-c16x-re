// lib_step1d_u16_x16 @ 0982c8  (52 bytes)

/* 1D step lookup: u16 data, u16 axis, x=R13 -> data[largest i with a[i]<=x] */

undefined2 lib_step1d_u16_x16(ushort param_1,ushort param_2)

{
  ushort *puVar1;
  short *psVar2;
  ushort *puVar3;
  ushort uVar4;
  
  uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  psVar2 = *(short **)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  puVar3 = (ushort *)((short)psVar2 + *psVar2 + *psVar2);
  if (param_2 < *puVar3) {
    puVar1 = (ushort *)(psVar2 + 1);
    if (param_2 == *puVar1 || param_2 < *puVar1) goto LAB_0982f2;
    do {
      puVar3 = puVar3 + -1;
    } while (param_2 < *puVar3);
  }
  uVar4 = (short)puVar3 + (uVar4 - (short)(psVar2 + 1));
LAB_0982f2:
  DPP0 = 0x3c;
  return *(undefined2 *)
          ((uint3)uVar4 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) * 0x4000);
}


/* ---- disassembly ----
0982c8  mov r10,[r12]
0982ca  mov r2,[r12+#0x4]
0982ce  mov r5,[r12+#0x6]
0982d2  mov r12,[r12+#0x2]
0982d6  mov 0xfe00,r5
0982da  mov r1,r2
0982dc  add r1,[r2]
0982de  add r1,[r2+]
0982e0  cmp r13,[r1]
0982e2  jmpr cc_NC,0x0982ee
0982e4  cmp r13,[r2]
0982e6  jmpr cc_ULE,0x0982f2
0982e8  LAB_0982e8: sub r1,#0x2
0982ea  cmp r13,[r1]
0982ec  jmpr cc_C,0x0982e8
0982ee  LAB_0982ee: sub r1,r2
0982f0  add r10,r1
0982f2  LAB_0982f2: extp r12, #0x1
0982f4  mov r4,[r10]
0982f6  mov 0xfe00,#0x3c
0982fa  rets
*/
