// diag_ae_o2_heater_apply @ 0b9aba  (284 bytes)

/* CORRECTS diag_devctl_engine_check: puts the lambda heater test ($AE 14) into effect: FD48.14
   stops the normal control, the outputs F72A (front) and F72C (rear) get full on (0x48F4) or 0.
   Engine stopped only, else NRC E3 and all tests end. It was meant to repeat from 100 ms timer 32
   (0xF664, pointer 0x92EC4), but nothing starts that timer: the code writes 2 into 0xF6AA instead
   (0b9afc), the highest reading of the air meter (0a1b20). So it runs only once per request, and
   FD48.14 is cleared nowhere else */

ushort diag_ae_o2_heater_apply(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  DAT_00fd48 = DAT_00fd48 & 0xbfff;
  uVar2 = lib_bitset_u32(0,0,8);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  if (((DAT_00d0f6 & DAT_00d34a) == 0 && (DAT_00d0f8 & DAT_00d34c) == 0) &&
     (uVar2 = lib_bitset_u32(0,0,9),
     ((ushort)uVar2 & DAT_00d34a) == 0 && ((ushort)((uint)uVar2 >> 0x10) & DAT_00d34c) == 0)) {
    uVar1 = 0;
  }
  else {
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    v_maf_seg_max = 2;
    if ((bRam0917f5 & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3(0);
      diag_devctl_stop_all();
      uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      DAT_00fd48 = DAT_00fd48 | 0x4000;
      uVar2 = lib_bitset_u32(0,0,8);
      if (((ushort)uVar2 & DAT_00d34e) == 0 && ((ushort)((uint)uVar2 >> 0x10) & DAT_00d350) == 0) {
        v_o2h_front_pwm_out = 0;
      }
      else {
        v_o2h_front_pwm_out = 0x48f4;
      }
    }
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    if ((bRam0917ff & v_eng_flags) != 0) {
      DAT_00fd48 = DAT_00fd48 | 0x4000;
      uVar2 = lib_bitset_u32(0,0,9);
      DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
      DAT_00d0f6 = (ushort)uVar2;
      uVar1 = (ushort)uVar2 & DAT_00d34e | DAT_00d0f8 & DAT_00d350;
      if (uVar1 != 0) {
        v_o2h_rear_pwm_out = 0x48f4;
        return uVar1;
      }
      v_o2h_rear_pwm_out = 0;
      return uVar1;
    }
    DAT_00d0cd = 3;
    DAT_00d0ce = 0;
    diag_devctl_abort_e3(0);
    uVar1 = diag_devctl_stop_all();
    uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  return uVar1;
}


/* ---- disassembly ----
0b9aba  bclr 0xfd48.0xe
0b9abc  mov r12,#0x0
0b9abe  mov r13,#0x0
0b9ac0  mov r14,#0x8
0b9ac2  calls 0x0ae07a
0b9ac6  mov 0xd0f6,r4
0b9aca  mov 0xd0f8,r5
0b9ace  and r4,0xd34a
0b9ad2  and r5,0xd34c
0b9ad6  or r4,r5
0b9ad8  jmpr cc_NE,0x0b9afa
0b9ada  mov r12,#0x0
0b9adc  mov r13,#0x0
0b9ade  mov r14,#0x9
0b9ae0  calls 0x0ae07a
0b9ae4  mov 0xd0f6,r4
0b9ae8  mov 0xd0f8,r5
0b9aec  and r4,0xd34a
0b9af0  and r5,0xd34c
0b9af4  or r4,r5
0b9af6  jmpa cc_EQ,0x0b9bd4
0b9afa  LAB_0b9afa: mov r12,#0x2
0b9afc  mov 0xf6aa,r12
0b9b00  movbz r13,0x97f5
0b9b04  and r13,0xfdbe
0b9b08  jmpr cc_EQ,0x0b9b58
0b9b0a  bset 0xfd48.0xe
0b9b0c  mov r12,#0x0
0b9b0e  mov r13,#0x0
0b9b10  mov r14,#0x8
0b9b12  calls 0x0ae07a
0b9b16  mov 0xd0f6,r4
0b9b1a  mov 0xd0f8,r5
0b9b1e  and r4,0xd34e
0b9b22  and r5,0xd350
0b9b26  or r4,r5
0b9b28  jmpr cc_EQ,0x0b9b42
0b9b2a  mov r12,#0x493e
0b9b2e  mov r14,#0xff00
0b9b32  mulu r12,r14
0b9b34  mov r12,0xfe0c
0b9b38  mov r13,0xff1c
0b9b3c  mov 0xf72a,r12
0b9b40  jmpr cc_UC,0x0b9b6a
0b9b42  LAB_0b9b42: mov r12,#0x493e
0b9b46  mov r14,#0x0
0b9b48  mulu r12,r14
0b9b4a  mov r12,0xfe0c
0b9b4e  mov r13,0xff1c
0b9b52  mov 0xf72a,r12
0b9b56  jmpr cc_UC,0x0b9b6a
0b9b58  LAB_0b9b58: movb RL1,#0x3
0b9b5a  movb 0xd0cd,RL1
0b9b5e  movb 0xd0ce,0xff1c
0b9b62  calls 0x0ae094
0b9b66  calls 0x0b908a
0b9b6a  LAB_0b9b6a: movbz r12,0x97ff
0b9b6e  and r12,0xfdbe
0b9b72  jmpr cc_EQ,0x0b9bc2
0b9b74  bset 0xfd48.0xe
0b9b76  mov r12,#0x0
0b9b78  mov r13,#0x0
0b9b7a  mov r14,#0x9
0b9b7c  calls 0x0ae07a
0b9b80  mov 0xd0f6,r4
0b9b84  mov 0xd0f8,r5
0b9b88  and r4,0xd34e
0b9b8c  and r5,0xd350
0b9b90  or r4,r5
0b9b92  jmpr cc_EQ,0x0b9bac
0b9b94  mov r12,#0x493e
0b9b98  mov r14,#0xff00
0b9b9c  mulu r12,r14
0b9b9e  mov r12,0xfe0c
0b9ba2  mov r13,0xff1c
0b9ba6  mov 0xf72c,r12
0b9baa  rets
0b9bac  LAB_0b9bac: mov r12,#0x493e
0b9bb0  mov r14,#0x0
0b9bb2  mulu r12,r14
0b9bb4  mov r12,0xfe0c
0b9bb8  mov r13,0xff1c
0b9bbc  mov 0xf72c,r12
0b9bc0  rets
0b9bc2  LAB_0b9bc2: movb RL1,#0x3
0b9bc4  movb 0xd0cd,RL1
0b9bc8  movb 0xd0ce,0xff1c
0b9bcc  calls 0x0ae094
0b9bd0  calls 0x0b908a
0b9bd4  LAB_0b9bd4: rets
*/
