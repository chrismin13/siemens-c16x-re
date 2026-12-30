// lib_step1d_u8_x16 @ 0982fc  (54 bytes)

/* 1D step lookup: u8 data, u16 axis, x=R13 -> data[largest i with a[i]<=x] */

undefined1 lib_step1d_u8_x16(ushort param_1,ushort param_2)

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
    if (param_2 == *puVar1 || param_2 < *puVar1) goto LAB_098328;
    do {
      puVar3 = puVar3 + -1;
    } while (param_2 < *puVar3);
  }
  uVar4 = uVar4 + ((ushort)((short)puVar3 - (short)(psVar2 + 1)) >> 1);
LAB_098328:
  DPP0 = 0x3c;
  return *(undefined1 *)
          ((uint3)uVar4 + (uint3)*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) * 0x4000);
}


/* ---- disassembly ----
0982fc  mov r10,[r12]
0982fe  mov r2,[r12+#0x4]
098302  mov r5,[r12+#0x6]
098306  mov r12,[r12+#0x2]
09830a  mov 0xfe00,r5
09830e  mov r1,r2
098310  add r1,[r2]
098312  add r1,[r2+]
098314  cmp r13,[r1]
098316  jmpr cc_NC,0x098322
098318  cmp r13,[r2]
09831a  jmpr cc_ULE,0x098328
09831c  LAB_09831c: sub r1,#0x2
09831e  cmp r13,[r1]
098320  jmpr cc_C,0x09831c
098322  LAB_098322: sub r1,r2
098324  shr r1,#0x1
098326  add r10,r1
098328  LAB_098328: extp r12, #0x1
09832a  movb RL4,[r10]
09832c  mov 0xfe00,#0x3c
098330  rets
*/
