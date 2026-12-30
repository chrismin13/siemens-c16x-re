// knk_ctrl_init @ 0c1c7c  (386 bytes)

/* Initializes knock control flags (0xFD44/46/48), heals DTCs 0x1C..0x20, clamps NVM adapt 0xE790 <=
   0xF1AF0 (24), resets noise floors & retard arrays */

void knk_ctrl_init(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xbfff;
  v_knk_gain_adapt_err = 0;
  obd_fault_report_imm(0x1e,0x80,1);
  uVar5 = v_knk_flags_a;
  uVar7 = PSW;
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xfbff | ((uVar7 & 0x40) >> 6) << 10;
  obd_fault_report_imm(0x1c,0x80,1);
  uVar5 = v_knk_flags_a;
  uVar7 = PSW;
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xfdff | ((uVar7 & 0x40) >> 6) << 9;
  obd_fault_report_imm(0x20,0x80,1);
  uVar7 = PSW;
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xfffe | (uVar7 & 0x40) >> 6;
  DAT_00e207 = 0;
  v_knk_diag_int_diff = 0;
  DAT_00e206 = 0;
  uVar8 = v_cam_flags_c;
  v_cam_flags_c = uVar8 & 0x7fff;
  uVar8 = v_cam_flags_c;
  v_cam_flags_c = uVar8 & 0xbfff;
  v_knk_init_skip = 4;
  DAT_00e20c = DAT_0f1abc;
  uVar7 = 1;
  v_knk_excess_ratio = 0;
  v_knk_trans_ret = 0;
  v_knk_trans_state = 0;
  DAT_00e21f = 0;
  DAT_00e21b = 0;
  DAT_00e21c = 0;
  v_knk_avg_ret = 0;
  uVar8 = 0;
  do {
    (&v_knk_int_cyl)[uVar8] = 0;
    (&v_knk_fast_ret)[uVar8] = 0;
    uVar1 = uVar8 + 0xe790;
    bVar6 = c_knk_adapt_init_max;
    if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < c_knk_adapt_init_max) {
      bVar6 = *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    }
    sys_ram_csum_write_u8(uVar1,bVar6);
    bVar6 = *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    bVar2 = DAT_00e21c;
    bVar3 = DAT_00e21c;
    if (bVar6 != bVar3 && bVar2 <= bVar6) {
      DAT_00e21c = *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    }
    (&DAT_00e212)[uVar8] = 0;
    *(undefined2 *)((int3)&v_knk_recov_tmrs + (uint3)(uVar8 << 1)) = 0;
    (&v_knk_final_ret)[uVar8] = 0;
    if (uVar8 == 0) {
      if ((DAT_0f1ab8 & uVar7) == 0) {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 & 0xfff7;
      }
      else {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 | 8;
      }
      uVar7 = uVar7 << 1;
    }
    else if (uVar8 == 1) {
      if ((DAT_0f1ab8 & uVar7) == 0) {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 & 0xffef;
      }
      else {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 | 0x10;
      }
      uVar7 = uVar7 << 1;
    }
    else if (uVar8 == 2) {
      if ((DAT_0f1ab8 & uVar7) == 0) {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 & 0xffdf;
      }
      else {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 | 0x20;
      }
      uVar7 = uVar7 << 1;
    }
    else if (uVar8 == 3) {
      if ((DAT_0f1ab8 & uVar7) == 0) {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 & 0xffbf;
      }
      else {
        uVar1 = v_knk_flags_a;
        v_knk_flags_a = uVar1 | 0x40;
      }
      uVar7 = uVar7 << 1;
    }
    uVar8 = uVar8 + 1;
  } while (uVar8 < 4);
  uVar4 = DAT_00e21c;
  DAT_00e21b = uVar4;
  DAT_00e21c = 0;
  obd_fault_report_imm(0x1f,0x80,1);
  uVar5 = v_knk_flags_b;
  uVar7 = PSW;
  uVar8 = v_knk_flags_b;
  v_knk_flags_b = uVar8 & 0xfffb | ((uVar7 & 0x40) >> 6) << 2;
  obd_fault_report_imm(0x1d,0x80,1);
  uVar5 = v_knk_flags_b;
  uVar7 = PSW;
  uVar8 = v_knk_flags_b;
  v_knk_flags_b = uVar8 & 0xfffd | ((uVar7 & 0x40) >> 6) << 1;
  DAT_00e220 = 0;
  v_knk_ch2_diag_diff = 0;
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xfffb;
  uVar8 = v_knk_flags_a;
  v_knk_flags_a = uVar8 & 0xfffd;
  DAT_00e225 = DAT_0f1abc;
  return;
}


/* ---- disassembly ----
0c1c7c  mov [-r0],r9
0c1c7e  mov [-r0],r8
0c1c80  mov [-r0],r6
0c1c82  bclr 0xfd46.0xe
0c1c84  mov 0xcdf8,0xff1c
0c1c88  mov r12,#0x1e
0c1c8c  mov r13,#0x80
0c1c90  mov r14,#0x1
0c1c92  calls 0x0ae4fc
0c1c96  bmov 0xfd46.0xa,0xff10.0x6
0c1c9a  mov r12,#0x1c
0c1c9e  mov r13,#0x80
0c1ca2  mov r14,#0x1
0c1ca4  calls 0x0ae4fc
0c1ca8  bmov 0xfd46.0x9,0xff10.0x6
0c1cac  mov r12,#0x20
0c1cb0  mov r13,#0x80
0c1cb4  mov r14,#0x1
0c1cb6  calls 0x0ae4fc
0c1cba  bmov 0xfd46.0x0,0xff10.0x6
0c1cbe  movb 0xe207,0xff1c
0c1cc2  mov 0xce02,0xff1c
0c1cc6  movb 0xe206,0xff1c
0c1cca  bclr 0xfd44.0xf
0c1ccc  bclr 0xfd44.0xe
0c1cce  movb RL4,#0x4
0c1cd0  movb 0xe205,RL4
0c1cd4  movb RL5,0x1abc
0c1cd8  movb 0xe20c,RL5
0c1cdc  mov r8,#0x1
0c1cde  mov 0xcdfc,0xff1c
0c1ce2  movb 0xe21e,0xff1c
0c1ce6  movb 0xe21d,0xff1c
0c1cea  movb 0xe21f,0xff1c
0c1cee  movb 0xe21b,0xff1c
0c1cf2  movb 0xe21c,0xff1c
0c1cf6  movb 0xe1fe,0xff1c
0c1cfa  mov r9,#0x0
0c1cfc  LAB_0c1cfc: movb RL4,#0x0
0c1cfe  movb [r9+#0xe1ff],RL4
0c1d02  movb [r9+#0xe216],RL4
0c1d06  mov r6,#0xe790
0c1d0a  add r6,r9
0c1d0c  mov r12,r6
0c1d0e  movb RL4,[r6]
0c1d10  cmpb RL4,0x1af0
0c1d14  jmpr cc_NC,0x0c1d1c
0c1d16  jmpr cc_UC,0x0c1d18
0c1d18  LAB_0c1d18: movb RL4,[r6]
0c1d1a  jmpr cc_UC,0x0c1d20
0c1d1c  LAB_0c1d1c: movb RL4,0x1af0
0c1d20  LAB_0c1d20: movbz r13,RL4
0c1d22  calls 0x09aa26
0c1d26  movb RL4,[r6]
0c1d28  cmpb RL4,0xe21c
0c1d2c  jmpr cc_ULE,0x0c1d36
0c1d2e  jmpr cc_UC,0x0c1d30
0c1d30  LAB_0c1d30: movb 0xe21c,[r6]
0c1d34  jmpr cc_UC,0x0c1d36
0c1d36  LAB_0c1d36: movb RL4,#0x0
0c1d38  movb [r9+#0xe212],RL4
0c1d3c  mov r4,#0x0
0c1d3e  mov r5,r9
0c1d40  shl r5,#0x1
0c1d42  mov [r5+#0xce10],r4
0c1d46  movb RL4,#0x0
0c1d48  movb [r9+#0xe1fa],RL4
0c1d4c  cmp r9,#0x0
0c1d4e  jmpr cc_EQ,0x0c1d5e
0c1d50  cmp r9,#0x1
0c1d52  jmpr cc_EQ,0x0c1d72
0c1d54  cmp r9,#0x2
0c1d56  jmpr cc_EQ,0x0c1d86
0c1d58  cmp r9,#0x3
0c1d5a  jmpr cc_EQ,0x0c1d9a
0c1d5c  jmpr cc_UC,0x0c1dac
0c1d5e  LAB_0c1d5e: movbz r4,0x1ab8
0c1d62  and r4,r8
0c1d64  cmp r4,#0x0
0c1d66  jmpr cc_EQ,0x0c1d6c
0c1d68  bset 0xfd46.0x3
0c1d6a  jmpr cc_UC,0x0c1d6e
0c1d6c  LAB_0c1d6c: bclr 0xfd46.0x3
0c1d6e  LAB_0c1d6e: shl r8,#0x1
0c1d70  jmpr cc_UC,0x0c1dac
0c1d72  LAB_0c1d72: movbz r4,0x1ab8
0c1d76  and r4,r8
0c1d78  cmp r4,#0x0
0c1d7a  jmpr cc_EQ,0x0c1d80
0c1d7c  bset 0xfd46.0x4
0c1d7e  jmpr cc_UC,0x0c1d82
0c1d80  LAB_0c1d80: bclr 0xfd46.0x4
0c1d82  LAB_0c1d82: shl r8,#0x1
0c1d84  jmpr cc_UC,0x0c1dac
0c1d86  LAB_0c1d86: movbz r4,0x1ab8
0c1d8a  and r4,r8
0c1d8c  cmp r4,#0x0
0c1d8e  jmpr cc_EQ,0x0c1d94
0c1d90  bset 0xfd46.0x5
0c1d92  jmpr cc_UC,0x0c1d96
0c1d94  LAB_0c1d94: bclr 0xfd46.0x5
0c1d96  LAB_0c1d96: shl r8,#0x1
0c1d98  jmpr cc_UC,0x0c1dac
0c1d9a  LAB_0c1d9a: movbz r4,0x1ab8
0c1d9e  and r4,r8
0c1da0  cmp r4,#0x0
0c1da2  jmpr cc_EQ,0x0c1da8
0c1da4  bset 0xfd46.0x6
0c1da6  jmpr cc_UC,0x0c1daa
0c1da8  LAB_0c1da8: bclr 0xfd46.0x6
0c1daa  LAB_0c1daa: shl r8,#0x1
0c1dac  LAB_0c1dac: add r9,#0x1
0c1dae  cmp r9,#0x4
0c1db0  jmpr cc_C,0x0c1cfc
0c1db2  movb RL4,0xe21c
0c1db6  movb 0xe21b,RL4
0c1dba  movb 0xe21c,0xff1c
0c1dbe  mov r12,#0x1f
0c1dc2  mov r13,#0x80
0c1dc6  mov r14,#0x1
0c1dc8  calls 0x0ae4fc
0c1dcc  bmov 0xfd48.0x2,0xff10.0x6
0c1dd0  mov r12,#0x1d
0c1dd4  mov r13,#0x80
0c1dd8  mov r14,#0x1
0c1dda  calls 0x0ae4fc
0c1dde  bmov 0xfd48.0x1,0xff10.0x6
0c1de2  movb 0xe220,0xff1c
0c1de6  mov 0xce22,0xff1c
0c1dea  bclr 0xfd46.0x2
0c1dec  bclr 0xfd46.0x1
0c1dee  movb RL4,0x1abc
0c1df2  movb 0xe225,RL4
0c1df6  mov r6,[r0+]
0c1df8  mov r8,[r0+]
0c1dfa  mov r9,[r0+]
0c1dfc  ret
*/
