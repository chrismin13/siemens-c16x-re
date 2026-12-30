// lib_rt_div_s32 @ 0df60a  (102 bytes)

/* Tasking C166 runtime signed 32/32-bit divide: R5:R4 = R5:R4 / R11:R10 (calls 0df68a if
   |divisor|>=65536) */

short lib_rt_div_s32(void)

{
  bool bVar1;
  bool bVar2;
  short in_r4;
  ushort in_r5;
  short sVar3;
  ushort in_r10;
  short in_r11;
  undefined4 uVar4;
  
  bVar1 = (short)in_r5 < 0;
  if (bVar1) {
    bVar2 = in_r4 != 0;
    in_r4 = -in_r4;
    in_r5 = -(ushort)bVar2 - in_r5;
  }
  if (in_r11 < 0) {
    bVar2 = in_r10 != 0;
    in_r10 = -in_r10;
    in_r11 = -(ushort)bVar2 - in_r11;
    bVar1 = !bVar1;
  }
  if (in_r11 == 0) {
    uVar4 = CONCAT22(in_r5 / in_r10,(short)(CONCAT22(in_r5 % in_r10,in_r4) / (uint)in_r10));
  }
  else {
    uVar4 = lib_rt_div_u32_long();
  }
  sVar3 = (short)((uint)uVar4 >> 0x10);
  if (bVar1) {
    sVar3 = -(ushort)((short)uVar4 != 0) - sVar3;
  }
  return sVar3;
}


/* ---- disassembly ----
0df60a  sub r0,#0x2
0df60c  mov [r0],0xff1c
0df610  or r5,r5
0df612  jmpr cc_SGE,0x0df62a
0df614  neg r5
0df616  neg r4
0df618  subc r5,#0x0
0df61a  mov [-r0],r5
0df61c  mov r5,[r0+#0x2]
0df620  xor r5,0xff1e
0df624  mov [r0+#0x2],r5
0df628  mov r5,[r0+]
0df62a  LAB_0df62a: or r11,r11
0df62c  jmpr cc_SGE,0x0df644
0df62e  neg r11
0df630  neg r10
0df632  subc r11,#0x0
0df634  mov [-r0],r11
0df636  mov r11,[r0+#0x2]
0df63a  xor r11,0xff1e
0df63e  mov [r0+#0x2],r11
0df642  mov r11,[r0+]
0df644  LAB_0df644: or r11,r11
0df646  jmpr cc_NE,0x0df65e
0df648  mov 0xfe0e,r5
0df64c  divu r10
0df64e  mov r5,0xfe0e
0df652  mov 0xfe0e,r4
0df656  divlu r10
0df658  mov r4,0xfe0e
0df65c  jmpr cc_UC,0x0df662
0df65e  LAB_0df65e: calls 0x0df68a
0df662  LAB_0df662: mov r11,[r0+]
0df664  jnb r11.0x0,0x0df66e
0df668  neg r5
0df66a  neg r4
0df66c  subc r5,#0x0
0df66e  LAB_0df66e: rets
*/
