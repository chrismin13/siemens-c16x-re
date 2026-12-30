// ac_press_diag_100ms @ 0a4d32  (186 bytes)

/* 100 ms (0d29d4): calls 09ff80; checks ACPS ADC mux ch7 (0xF922&0x3FF) against max 0xF17BC (1004)
   / min 0xF17C0 (14) when A/C fitted & 0xF2225==1; debounces DTC 1 (0ae28c) -> 0xFD22.3 */

ushort ac_press_diag_100ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  obd_inh_ac_press_diag();
  uVar4 = v_mon_flags_fd22;
  if (((((uVar4 & 4) == 0) && (uVar4 = v_diag_hist_flags, (uVar4 & 1) != 0)) &&
      (uVar4 = DAT_00fdaa, (uVar4 & 0x4000) != 0)) && (c_ac_tq_mode == '\x01')) {
    uVar5 = 0x10;
    uVar4 = v_adc_ac_press;
    if (c_ac_press_adc_max < (uVar4 & 0x3ff)) {
      uVar5 = 0x11;
    }
    else if ((uVar4 & 0x3ff) < c_ac_press_adc_min) {
      uVar5 = 0x12;
    }
  }
  else {
    uVar5 = 0;
  }
  *(ushort *)((uint3)(DAT_092326 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_092326 & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if (uVar5 >> 4 == 0) {
    uVar4 = *(ushort *)((uint3)(DAT_092326 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)(DAT_092326 & 0x3fff) + 0xf0000) & 0x200) == 0) || ((uVar5 & 0xf) != 0)
       ) {
      obd_fault_report_deb(1,uVar5,DAT_0f1706,DAT_0f175c,1);
      uVar4 = PSW;
      cVar3 = (char)((uVar4 & 0x40) >> 6);
    }
    else {
      cVar3 = '\0';
    }
    uVar4 = (ushort)cVar3;
  }
  uVar1 = PSW;
  uVar5 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_mon_flags_fd22;
  uVar2 = PSW;
  uVar5 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar5 & 0xfff7 | ((uVar2 & 0x40) >> 6) << 3;
  return uVar4;
}


/* ---- disassembly ----
0a4d32  mov [-r0],r9
0a4d34  mov [-r0],r8
0a4d36  calls 0x09ff80
0a4d3a  jb 0xfd22.0x2,0x0a4d72
0a4d3e  jnb 0xfdf2.0x0,0x0a4d72
0a4d42  jnb 0xfdaa.0xe,0x0a4d72
0a4d46  movb RL4,0x2225
0a4d4a  cmpb RL4,#0x1
0a4d4c  jmpr cc_NE,0x0a4d72
0a4d4e  mov r9,#0x10
0a4d52  mov r8,0xf922
0a4d56  and r8,#0x3ff
0a4d5a  cmp r8,0x17bc
0a4d5e  jmpr cc_ULE,0x0a4d66
0a4d60  mov r9,#0x11
0a4d64  jmpr cc_UC,0x0a4d74
0a4d66  LAB_0a4d66: cmp r8,0x17c0
0a4d6a  jmpr cc_NC,0x0a4d74
0a4d6c  mov r9,#0x12
0a4d70  jmpr cc_UC,0x0a4d74
0a4d72  LAB_0a4d72: mov r9,#0x0
0a4d74  LAB_0a4d74: mov r4,#0x10
0a4d78  and r4,r9
0a4d7a  shr r4,#0x4
0a4d7c  mov r5,0x6326
0a4d80  and r4,#0x1
0a4d82  shl r4,#0x4
0a4d84  mov r2,[r5]
0a4d86  and r2,#0xffef
0a4d8a  or r2,r4
0a4d8c  shr r4,#0x4
0a4d8e  mov [r5],r2
0a4d90  cmp r4,#0x0
0a4d92  jmpr cc_EQ,0x0a4dd0
0a4d94  jmpr cc_UC,0x0a4d96
0a4d96  LAB_0a4d96: mov r4,0x6326
0a4d9a  mov r5,[r4]
0a4d9c  jnb r5.0x9,0x0a4db0
0a4da0  jmpr cc_UC,0x0a4da2
0a4da2  LAB_0a4da2: mov r4,#0xf
0a4da4  and r4,r9
0a4da6  cmp r4,#0x0
0a4da8  jmpr cc_NE,0x0a4db0
0a4daa  jmpr cc_UC,0x0a4dac
0a4dac  LAB_0a4dac: movb RL4,#0x0
0a4dae  jmpr cc_UC,0x0a4dcc
0a4db0  LAB_0a4db0: mov r4,#0x1
0a4db2  mov [-r0],r4
0a4db4  mov r12,r4
0a4db6  mov r13,r9
0a4db8  movbz r14,0x1706
0a4dbc  movbz r15,0x175c
0a4dc0  calls 0x0ae28c
0a4dc4  add r0,#0x2
0a4dc6  movb RL4,#0x0
0a4dc8  bmov r4.0x0,0xff10.0x6
0a4dcc  LAB_0a4dcc: movbs r4,RL4
0a4dce  jmpr cc_UC,0x0a4ddc
0a4dd0  LAB_0a4dd0: mov r4,0x6326
0a4dd4  mov r5,[r4]
0a4dd6  shr r5,#0x8
0a4dd8  and r5,#0x1
0a4dda  mov r4,r5
0a4ddc  LAB_0a4ddc: cmp r4,#0x0
0a4dde  bmovn 0xff10.0x6,0xff10.0x3
0a4de2  bmov 0xfd22.0x3,0xff10.0x6
0a4de6  mov r8,[r0+]
0a4de8  mov r9,[r0+]
0a4dea  rets
*/
