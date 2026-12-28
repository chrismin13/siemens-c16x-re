// diag_ae_idle_min_b @ 0b96d8  (130 bytes)

/* Tester $AE 32: lowest idle speed while FDC4.6 is set (a gearbox in drive). As $AE 31, but with
   E772, used at 0c8266, and the lowest accepted value is the larger warm end of the maps 0x7CFFC
   and 0x7D008. Saved at key-off (FD16.1) */

void diag_ae_idle_min_b(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if (DAT_00c736 == '\a') {
    lib_axis_idx_a_u8(0xef6,0x1c,0xff);
    uVar1 = lib_split1d_step_u16(0xffc,0x1f);
    uVar2 = lib_split1d_step_u16(0x1008,0x1f);
    if (uVar2 <= uVar1) {
      uVar1 = uVar2;
    }
    if ((0x5d < DAT_00c73a) || ((ushort)DAT_00c73a < uVar1 >> 4)) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      return;
    }
    v_idle_floor_auto_gear = (ushort)DAT_00c73a << 4;
  }
  else {
    if (DAT_00c736 != '\0') {
      v_diag_nrc = 0x31;
      return;
    }
    v_idle_floor_auto_gear = 0;
  }
  DAT_00fd16 = DAT_00fd16 | 2;
  return;
}


/* ---- disassembly ----
0b96d8  mov [-r0],r8
0b96da  movb RL1,0xc736
0b96de  cmpb RL1,#0x7
0b96e0  jmpr cc_NE,0x0b9740
0b96e2  mov r12,#0xef6
0b96e6  mov r13,#0x1c
0b96ea  mov r14,#0xff
0b96ee  calls 0x0a33a8
0b96f2  mov r12,#0xffc
0b96f6  mov r13,#0x1f
0b96fa  calls 0x0a3364
0b96fe  mov r8,r4
0b9700  mov r12,#0x1008
0b9704  mov r13,#0x1f
0b9708  calls 0x0a3364
0b970c  mov r12,r4
0b970e  cmp r12,r8
0b9710  jmpr cc_ULE,0x0b9714
0b9712  mov r12,r8
0b9714  LAB_0b9714: movb RL1,0xc73a
0b9718  cmpb RL1,#0x5d
0b971c  jmpr cc_UGT,0x0b9730
0b971e  shr r12,#0x4
0b9720  movbz r8,RL1
0b9722  cmp r12,r8
0b9724  jmpr cc_UGT,0x0b9730
0b9726  movbz r8,RL1
0b9728  shl r8,#0x4
0b972a  mov 0xe772,r8
0b972e  jmpr cc_UC,0x0b974a
0b9730  LAB_0b9730: movb RL1,#0x3
0b9732  movb 0xd0cd,RL1
0b9736  movb 0xd0ce,0xff1c
0b973a  calls 0x0ae094
0b973e  jmpr cc_UC,0x0b9756
0b9740  LAB_0b9740: movb RL1,0xc736
0b9744  jmpr cc_NE,0x0b974e
0b9746  mov 0xe772,0xff1c
0b974a  LAB_0b974a: bset 0xfd16.0x1
0b974c  jmpr cc_UC,0x0b9756
0b974e  LAB_0b974e: movb RL1,#0x31
0b9752  movb 0xf435,RL1
0b9756  LAB_0b9756: mov r8,[r0+]
0b9758  rets
*/
