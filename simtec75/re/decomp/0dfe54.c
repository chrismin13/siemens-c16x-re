// lib_div_s32 @ 0dfe54  (42 bytes)

/* Divides two signed 32-bit numbers: R5:R4 / R11:R10, result R5:R4 rounded toward zero. Works on
   the amounts with 0dfe7e and puts the sign back */

short lib_div_s32(void)

{
  ushort extraout_r1;
  short sVar1;
  undefined4 uVar2;
  
  uVar2 = lib_div_u32();
  sVar1 = (short)((uint)uVar2 >> 0x10);
  if ((extraout_r1 & 0x8000) != 0) {
    sVar1 = -(ushort)((short)uVar2 != 0) - sVar1;
  }
  return sVar1;
}


/* ---- disassembly ----
0dfe54  mov [-r0],r1
0dfe56  mov r1,r5
0dfe58  jmpr cc_NN,0x0dfe60
0dfe5a  neg r5
0dfe5c  neg r4
0dfe5e  subc r5,#0x0
0dfe60  LAB_0dfe60: jnb r11.0xf,0x0dfe6c
0dfe64  cpl r1
0dfe66  neg r11
0dfe68  neg r10
0dfe6a  subc r11,#0x0
0dfe6c  LAB_0dfe6c: calls 0x0dfe7e
0dfe70  jnb r1.0xf,0x0dfe7a
0dfe74  neg r5
0dfe76  neg r4
0dfe78  subc r5,#0x0
0dfe7a  LAB_0dfe7a: mov r1,[r0+]
0dfe7c  rets
*/
