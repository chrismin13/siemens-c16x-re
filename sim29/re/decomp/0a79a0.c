// ccp_cal_page_select @ 0a79a0  (88 bytes)

/* Switches calibration page: seg 0x0F -> Flash reference (099c12, DPP2=0x3F, 0xE456=0); seg 0x07 ->
   Emulation RAM working page (atomic ADDRSEL2=0x504, DPP2=0x417, 0xE456=0xF6); returns 1 on success
    */

undefined2 ccp_cal_page_select(short param_1,short param_2)

{
  undefined2 uVar1;
  
  if ((param_2 == 0xf) && (param_1 == 0)) {
    nvm_vid_overlay_restore(0,0xf);
    DAT_00e454 = 0;
    DAT_00e456 = 0;
    uVar1 = 1;
  }
  else if ((param_2 == 7) && (param_1 == 0)) {
    __atomic(3);
    ADDRSEL2 = 0x504;
    DPP2 = 0x417;
    DAT_00e454 = 0;
    DAT_00e456 = 0xf6;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


/* ---- disassembly ----
0a79a0  mov [-r0],r13
0a79a2  mov [-r0],r12
0a79a4  mov [-r0],r9
0a79a6  mov r4,r12
0a79a8  mov r5,r13
0a79aa  cmp r5,#0xf
0a79ae  jmpr cc_NE,0x0a79b4
0a79b0  cmp r4,#0x0
0a79b2  jmpr cc_EQ,0x0a79c0
0a79b4  LAB_0a79b4: cmp r5,#0x7
0a79b6  jmpr cc_NE,0x0a79bc
0a79b8  cmp r4,#0x0
0a79ba  jmpr cc_EQ,0x0a79d2
0a79bc  LAB_0a79bc: jmpa cc_UC,0x0a79ee
0a79c0  LAB_0a79c0: calls 0x099c12
0a79c4  mov 0xe454,0xff1c
0a79c8  mov 0xe456,0xff1c
0a79cc  mov r9,#0x1
0a79ce  jmpa cc_UC,0x0a79f0
0a79d2  LAB_0a79d2: atomic #0x3
0a79d4  mov 0xfe1a,#0x504
0a79d8  mov 0xfe04,#0x417
0a79dc  nop
0a79de  mov 0xe454,0xff1c
0a79e2  mov r4,#0xf6
0a79e6  mov 0xe456,r4
0a79ea  mov r9,#0x1
0a79ec  jmpr cc_UC,0x0a79f0
0a79ee  LAB_0a79ee: mov r9,#0x0
0a79f0  LAB_0a79f0: mov r4,r9
0a79f2  mov r9,[r0+]
0a79f4  add r0,#0x4
0a79f6  rets
*/
