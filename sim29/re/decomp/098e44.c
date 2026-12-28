// FUN_098e44 @ 098e44  (36 bytes)

undefined4 FUN_098e44(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (ushort)((uint)param_2 * (uint)param_3);
  if ((short)((uint)param_2 * (uint)param_3 >> 0x10) == 0) {
    uVar2 = (ushort)((uint)param_1 * (uint)param_3 >> 0x10);
    if (!CARRY2(uVar1,uVar2)) {
      return CONCAT22(uVar1 + uVar2,(short)((uint)param_1 * (uint)param_3));
    }
  }
  return 0xffffffff;
}


/* ---- disassembly ----
098e44  mulu r13,r14
098e46  cmp 0xfe0c,#0x0
098e4a  jmpr cc_NE,0x098e5e
098e4c  mov r5,0xfe0e
098e50  mulu r12,r14
098e52  add r5,0xfe0c
098e56  jmpr cc_C,0x098e5e
098e58  mov r4,0xfe0e
098e5c  rets
098e5e  LAB_098e5e: mov r5,#0xffff
098e62  mov r4,#0xffff
098e66  rets
*/
