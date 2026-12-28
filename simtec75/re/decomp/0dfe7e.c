// lib_div_u32 @ 0dfe7e  (130 bytes)

/* Divides two unsigned 32-bit numbers: R5:R4 / R11:R10, result R5:R4, rest dropped. Two 16-bit
   steps when the divisor fits in 16 bits, else one estimate that is corrected by at most 1. A
   divisor of 0 is not caught here */

uint lib_div_u32(void)

{
  uint uVar1;
  int iVar2;
  short sVar4;
  ushort in_r2;
  short sVar5;
  ushort in_r4;
  ushort uVar6;
  ushort in_r5;
  ushort uVar7;
  ushort in_r10;
  ushort in_r11;
  ushort uVar8;
  ushort uVar3;
  
  if (in_r11 != 0) {
    sVar5 = LZCOUNT(in_r11);
    if (sVar5 == 0) {
      uVar7 = 0;
      uVar6 = in_r5;
      uVar8 = in_r11;
    }
    else {
      sVar4 = -sVar5;
      uVar7 = in_r5 >> sVar4;
      uVar6 = in_r4 >> sVar4 | in_r5 << sVar5;
      uVar8 = in_r11 << sVar5 | in_r10 >> sVar4;
    }
    uVar1 = CONCAT22(uVar7,uVar6) / (uint)uVar8;
    uVar6 = (ushort)uVar1;
    iVar2 = (uVar1 & 0xffff) * (uint)in_r10;
    uVar8 = (ushort)iVar2;
    uVar3 = (ushort)((uint)iVar2 >> 0x10);
    uVar7 = uVar6 * in_r11 + uVar3;
    if ((CARRY2(uVar6 * in_r11,uVar3)) ||
       ((uVar7 - in_r2 != (ushort)(uVar8 < in_r5) || uVar8 != in_r5) &&
        (in_r2 <= uVar7 && (uVar7 != in_r2 || uVar8 >= in_r5)))) {
      uVar6 = uVar6 - 1;
    }
    return (uint)uVar6;
  }
  return CONCAT22(in_r5 / in_r10,(short)(CONCAT22(in_r5 % in_r10,in_r4) / (uint)in_r10));
}


/* ---- disassembly ----
0dfe7e  mov [-r0],r2
0dfe80  prior r2,r11
0dfe82  jmpr cc_NE,0x0dfea4
0dfe84  mov 0xfe0e,r5
0dfe88  divu r10
0dfe8a  mov r2,0xfe0c
0dfe8e  mov r5,0xfe0e
0dfe92  mov 0xfe0c,r2
0dfe96  mov 0xfe0e,r4
0dfe9a  divlu r10
0dfe9c  mov r4,0xfe0e
0dfea0  mov r2,[r0+]
0dfea2  rets
0dfea4  LAB_0dfea4: mov [-r0],r5
0dfea6  mov [-r0],r4
0dfea8  mov [-r0],r10
0dfeaa  mov [-r0],r11
0dfeac  cmp r2,#0x0
0dfeae  jmpr cc_NE,0x0dfeb6
0dfeb0  mov r4,r5
0dfeb2  mov r5,#0x0
0dfeb4  jmpr cc_UC,0x0dfeca
0dfeb6  LAB_0dfeb6: shl r11,r2
0dfeb8  neg r2
0dfeba  shr r10,r2
0dfebc  or r11,r10
0dfebe  mov r10,r5
0dfec0  shr r5,r2
0dfec2  shr r4,r2
0dfec4  neg r2
0dfec6  shl r10,r2
0dfec8  or r4,r10
0dfeca  LAB_0dfeca: mov 0xfe0c,r5
0dfece  mov 0xfe0e,r4
0dfed2  divlu r11
0dfed4  mov r4,0xfe0e
0dfed8  mov r11,[r0+]
0dfeda  mov r10,[r0+]
0dfedc  mulu r4,r11
0dfede  mov r5,0xfe0e
0dfee2  mulu r4,r10
0dfee4  add r5,0xfe0c
0dfee8  mov r11,0xfe0e
0dfeec  jmpr cc_NC,0x0dfef2
0dfeee  add r0,#0x4
0dfef0  jmpr cc_UC,0x0dfef8
0dfef2  LAB_0dfef2: sub r11,[r0+]
0dfef4  subc r5,[r0+]
0dfef6  jmpr cc_ULE,0x0dfefa
0dfef8  LAB_0dfef8: sub r4,#0x1
0dfefa  LAB_0dfefa: mov r5,#0x0
0dfefc  mov r2,[r0+]
0dfefe  rets
*/
