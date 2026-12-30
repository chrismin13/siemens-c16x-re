// lib_axis_set_a_u8 @ 0973ea  (86 bytes)

/* split axis A, byte axis (R12 off, R13 page, RL14 x) -> idx 0xF411, frac 0xF718; restores
   DPP0=0x3C */

void lib_axis_set_a_u8(ushort param_1,undefined2 param_2,byte param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  DPP0 = param_2;
  pbVar2 = (byte *)(param_1 + 1);
  pbVar1 = (byte *)(param_1 + *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000));
  pbVar4 = pbVar1;
  if ((param_3 < *pbVar1) && (pbVar4 = pbVar2, param_3 != *pbVar2 && *pbVar2 <= param_3)) {
    do {
      pbVar3 = pbVar1;
      pbVar1 = pbVar3 + -1;
    } while (param_3 < *pbVar1);
    pbVar4 = pbVar1;
    if (param_3 != *pbVar1) {
      v_lib_axis_a_idx = (char)pbVar1 - (char)pbVar2;
      v_lib_axis_a_frac =
           (short)(((uint)(byte)(param_3 - *pbVar1) << 0x10) /
                  (uint)(byte)(*(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) - *pbVar1));
      DPP0 = 0x3c;
      return;
    }
  }
  v_lib_axis_a_idx = (char)pbVar4 - (char)pbVar2;
  v_lib_axis_a_frac = 0;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
0973ea  mov 0xfe00,r13
0973ee  mov r1,r12
0973f0  mov r4,r14
0973f2  mov r2,r1
0973f4  movb RL5,[r1+]
0973f6  movbz r5,RL5
0973f8  add r2,r5
0973fa  cmpb RL4,[r2]
0973fc  jmpr cc_NC,0x097430
0973fe  cmpb RL4,[r1]
097400  jmpr cc_ULE,0x09742e
097402  LAB_097402: sub r2,#0x1
097404  cmpb RL4,[r2]
097406  jmpr cc_C,0x097402
097408  jmpr cc_EQ,0x097430
09740a  subb RL4,[r2]
09740c  movbz 0xfe0c,RL4
097410  mov 0xfe0e,#0x0
097414  movb RL4,[r2+#0x1]
097418  subb RL4,[r2]
09741a  movbz r4,RL4
09741c  divlu r4
09741e  sub r2,r1
097420  movb 0xf411,RL2
097424  mov 0xf718,0xfe0e
097428  mov 0xfe00,#0x3c
09742c  rets
09742e  LAB_09742e: mov r2,r1
097430  LAB_097430: sub r2,r1
097432  movb 0xf411,RL2
097436  mov 0xf718,0xff1c
09743a  mov 0xfe00,#0x3c
09743e  rets
*/
