// lib_mul_s32_u16_sat @ 098d44  (78 bytes)

/* s32 (R13:R12) * u16 R14 -> s32 R5:R4, saturated */

undefined4 lib_mul_s32_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | (param_2 >> 0xf) << 6;
  if ((param_2 & 0x8000) != 0) {
    uVar1 = ~param_1;
    param_1 = uVar1 + 1;
    param_2 = ~param_2 + (ushort)(0xfffe < uVar1);
  }
  uVar1 = (ushort)((uint)param_2 * (uint)param_3);
  if ((short)((uint)param_2 * (uint)param_3 >> 0x10) == 0) {
    uVar3 = (ushort)((uint)param_1 * (uint)param_3);
    uVar2 = (ushort)((uint)param_1 * (uint)param_3 >> 0x10);
    uVar4 = uVar1 + uVar2;
    if ((!CARRY2(uVar1,uVar2)) && (-1 < (short)uVar4)) {
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        return CONCAT22(~uVar4 + (ushort)(0xfffe < ~uVar3),~uVar3 + 1);
      }
      goto LAB_098d90;
    }
  }
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    return 0x7fffffff;
  }
  uVar4 = 0x8000;
  uVar3 = 0;
LAB_098d90:
  return CONCAT22(uVar4,uVar3);
}


/* ---- disassembly ----
098d44  bmov 0xff10.0x6,r13.0xf
098d48  jnb r13.0xf,0x098d54
098d4c  cpl r12
098d4e  cpl r13
098d50  add r12,#0x1
098d52  addc r13,#0x0
098d54  LAB_098d54: mulu r13,r14
098d56  cmp 0xfe0c,#0x0
098d5a  jmpr cc_NE,0x098d7c
098d5c  mov r5,0xfe0e
098d60  mulu r12,r14
098d62  add r5,0xfe0c
098d66  jmpr cc_C,0x098d7c
098d68  jmpr cc_N,0x098d7c
098d6a  mov r4,0xfe0e
098d6e  jnb 0xff10.0x6,0x098d90
098d72  cpl r4
098d74  cpl r5
098d76  add r4,#0x1
098d78  addc r5,#0x0
098d7a  rets
098d7c  LAB_098d7c: jb 0xff10.0x6,0x098d8a
098d80  mov r5,#0x7fff
098d84  mov r4,#0xffff
098d88  rets
098d8a  LAB_098d8a: mov r5,#0x8000
098d8e  mov r4,#0x0
098d90  LAB_098d90: rets
*/
