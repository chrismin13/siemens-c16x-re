// lib_rt_div_u32 @ 0df670  (26 bytes)

/* Tasking C166 runtime unsigned 32/32-bit divide: R5:R4 = R5:R4 / R11:R10 (fast path DIVLU when
   R11==0, else 0df68a) */

uint lib_rt_div_u32(void)

{
  uint uVar1;
  int iVar2;
  ushort in_r4;
  ushort uVar3;
  ushort uVar4;
  ushort in_r5;
  ushort in_r10;
  ushort uVar5;
  ushort in_r11;
  ushort uVar6;
  
  uVar3 = in_r4;
  uVar4 = in_r5;
  uVar5 = in_r10;
  uVar6 = in_r11;
  if (in_r11 != 0) {
    do {
      uVar5 = uVar5 >> 1 | uVar6 << 0xf;
      uVar3 = uVar3 >> 1 | uVar4 << 0xf;
      uVar4 = uVar4 >> 1;
      uVar6 = uVar6 >> 1;
    } while (uVar6 != 0);
    uVar1 = CONCAT22(uVar4,uVar3) / (uint)uVar5;
    uVar4 = (ushort)uVar1;
    iVar2 = (uVar1 & 0xffff) * (uint)in_r10;
    uVar3 = (ushort)((uint)iVar2 >> 0x10);
    uVar6 = uVar4 * in_r11 + uVar3;
    if (((CARRY2(uVar4 * in_r11,uVar3)) || (in_r5 < uVar6)) ||
       ((in_r5 <= uVar6 && (in_r4 < (ushort)iVar2)))) {
      uVar4 = uVar4 - 1;
    }
    return (uint)uVar4;
  }
  return CONCAT22(in_r5 / in_r10,(short)(CONCAT22(in_r5 % in_r10,in_r4) / (uint)in_r10));
}


/* ---- disassembly ----
0df670  or r11,r11
0df672  jmpr cc_NE,0x0df68a
0df674  mov 0xfe0e,r5
0df678  divu r10
0df67a  mov r5,0xfe0e
0df67e  mov 0xfe0e,r4
0df682  divlu r10
0df684  mov r4,0xfe0e
0df688  rets
*/
