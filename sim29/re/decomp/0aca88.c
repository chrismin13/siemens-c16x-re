// io_fpump_fb_diag_100ms @ 0aca88  (246 bytes)

/* 100 ms ctrl task (0x27): debounces relay feedback 0xC948.4 vs commanded 0xFD2E.9 -> reports DTC
   0x1A (disabled in Focus/Morgan/Caterham) via 0ae28c */

ushort io_fpump_fb_diag_100ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar4 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | (uVar4 & 1 ^ 1) << 6;
  uVar4 = PSW;
  if ((uVar4 & 0x40) == 0) {
    DAT_00e116 = DAT_0f1e0c;
    uVar1 = v_eng_state_flags;
    uVar4 = v_thst_fpump_flags;
    uVar5 = v_eng_state_flags;
    v_eng_state_flags = uVar5 & 0xfffb | ((uVar4 & 0x200) >> 9) << 2;
  }
  else {
    cVar3 = DAT_00e116;
    if (cVar3 != '\0') {
      DAT_00e116 = cVar3 + -1;
    }
  }
  io_fpump_diag_inh_eval();
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 1) == 0) && (cVar3 = DAT_00e116, cVar3 == '\0')) {
    uVar4 = v_thst_fpump_flags;
    if ((uVar4 & 0x200) == 0) {
      uVar4 = v_eng_state_flags;
      v_eng_state_flags = uVar4 & 0xfff7;
      uVar4 = v_eng_state_flags;
      v_eng_state_flags = uVar4 | 0x10;
    }
    else {
      uVar4 = v_eng_state_flags;
      v_eng_state_flags = uVar4 | 8;
      uVar4 = v_eng_state_flags;
      v_eng_state_flags = uVar4 & 0xffef;
    }
    uVar4 = v_eng_state_flags;
    if ((uVar4 & 8) == 0) {
      uVar4 = v_eng_state_flags;
      if ((uVar4 & 0x10) == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = 0x10;
        uVar4 = v_can_rx_flags_b;
        if ((uVar4 & 0x10) != 0) {
          uVar5 = 0x11;
        }
      }
    }
    else {
      uVar5 = 0x10;
      uVar4 = v_can_rx_flags_b;
      if ((uVar4 & 0x10) == 0) {
        uVar5 = 0x12;
      }
    }
  }
  else {
    uVar4 = v_eng_state_flags;
    v_eng_state_flags = uVar4 & 0xfff7;
    uVar4 = v_eng_state_flags;
    v_eng_state_flags = uVar4 & 0xffef;
    uVar5 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_092420 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092420 & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if (uVar5 >> 4 == 0) {
    uVar4 = *(ushort *)((uint3)((ushort)PTR_DAT_092420 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092420 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((uVar5 & 0xf) != 0)) {
      obd_fault_report_deb(0x1a,uVar5,DAT_0f1723,DAT_0f1779,1);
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
  uVar1 = v_ign_coil_fault_flags;
  uVar2 = PSW;
  uVar5 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar5 & 0xfffb | ((uVar2 & 0x40) >> 6) << 2;
  return uVar4;
}


/* ---- disassembly ----
0aca88  mov [-r0],r9
0aca8a  bcmp 0xfd30.0x2,0xfd2e.0x9
0aca8e  bmovn 0xff10.0x6,0xff10.0x0
0aca92  jnb 0xff10.0x6,0x0acaa6
0aca96  movb RL4,0xe116
0aca9a  cmpb RL4,#0x0
0aca9c  jmpr cc_EQ,0x0acab2
0aca9e  subb RL4,#0x1
0acaa0  movb 0xe116,RL4
0acaa4  jmpr cc_UC,0x0acab2
0acaa6  LAB_0acaa6: movb RL4,0x1e0c
0acaaa  movb 0xe116,RL4
0acaae  bmov 0xfd30.0x2,0xfd2e.0x9
0acab2  LAB_0acab2: calls 0x0aca3e
0acab6  jb 0xfd30.0x0,0x0acb00
0acaba  movb RL4,0xe116
0acabe  cmpb RL4,#0x0
0acac0  jmpr cc_NE,0x0acb00
0acac2  jnb 0xfd2e.0x9,0x0acacc
0acac6  bset 0xfd30.0x3
0acac8  bclr 0xfd30.0x4
0acaca  jmpr cc_UC,0x0acad0
0acacc  LAB_0acacc: bclr 0xfd30.0x3
0acace  bset 0xfd30.0x4
0acad0  LAB_0acad0: jnb 0xfd30.0x3,0x0acae6
0acad4  mov r9,#0x10
0acad8  mov r4,0xc948
0acadc  jb r4.0x4,0x0acb06
0acae0  mov r9,#0x12
0acae4  jmpr cc_UC,0x0acb06
0acae6  LAB_0acae6: jnb 0xfd30.0x4,0x0acafc
0acaea  mov r9,#0x10
0acaee  mov r4,0xc948
0acaf2  jnb r4.0x4,0x0acb06
0acaf6  mov r9,#0x11
0acafa  jmpr cc_UC,0x0acb06
0acafc  LAB_0acafc: mov r9,#0x0
0acafe  jmpr cc_UC,0x0acb06
0acb00  LAB_0acb00: bclr 0xfd30.0x3
0acb02  bclr 0xfd30.0x4
0acb04  mov r9,#0x0
0acb06  LAB_0acb06: mov r4,#0x10
0acb0a  and r4,r9
0acb0c  shr r4,#0x4
0acb0e  mov r5,0x6420
0acb12  and r4,#0x1
0acb14  shl r4,#0x4
0acb16  mov r2,[r5]
0acb18  and r2,#0xffef
0acb1c  or r2,r4
0acb1e  shr r4,#0x4
0acb20  mov [r5],r2
0acb22  cmp r4,#0x0
0acb24  jmpr cc_EQ,0x0acb64
0acb26  jmpr cc_UC,0x0acb28
0acb28  LAB_0acb28: mov r4,0x6420
0acb2c  mov r5,[r4]
0acb2e  jnb r5.0x9,0x0acb42
0acb32  jmpr cc_UC,0x0acb34
0acb34  LAB_0acb34: mov r4,#0xf
0acb36  and r4,r9
0acb38  cmp r4,#0x0
0acb3a  jmpr cc_NE,0x0acb42
0acb3c  jmpr cc_UC,0x0acb3e
0acb3e  LAB_0acb3e: movb RL4,#0x0
0acb40  jmpr cc_UC,0x0acb60
0acb42  LAB_0acb42: mov r4,#0x1
0acb44  mov [-r0],r4
0acb46  mov r12,#0x1a
0acb4a  mov r13,r9
0acb4c  movbz r14,0x1723
0acb50  movbz r15,0x1779
0acb54  calls 0x0ae28c
0acb58  add r0,#0x2
0acb5a  movb RL4,#0x0
0acb5c  bmov r4.0x0,0xff10.0x6
0acb60  LAB_0acb60: movbs r4,RL4
0acb62  jmpr cc_UC,0x0acb70
0acb64  LAB_0acb64: mov r4,0x6420
0acb68  mov r5,[r4]
0acb6a  shr r5,#0x8
0acb6c  and r5,#0x1
0acb6e  mov r4,r5
0acb70  LAB_0acb70: cmp r4,#0x0
0acb72  bmovn 0xff10.0x6,0xff10.0x3
0acb76  bmov 0xfdf6.0x2,0xff10.0x6
0acb7a  mov r9,[r0+]
0acb7c  rets
*/
