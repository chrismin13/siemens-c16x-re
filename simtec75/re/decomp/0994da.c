// can_isotp_reset @ 0994da  (116 bytes)

/* ISO-TP back to idle: clears state 0xF3FA, lengths 0xF410/0xF3F8, frame counters, all bits of
   0xFD00 and the timer 0xF606; pointers 0xF412/0xF40C/0xF40A = 0xC200, room 0xF40E = 255; empties
   the one-frame buffer 0xF418/0xF420 for broadcast requests (0994da). Called when ISO-TP is opened
   (09856a), after an over-long pause and by the 1 s time limit (0994d4) */

void can_isotp_reset(void)

{
  ushort uVar1;
  
  v_isotp_timer = 0;
  v_isotp_txstate = 0;
  DAT_00f410 = 0;
  v_isotp_remain = 0;
  DAT_00f40e = 0xff;
  DAT_00f416 = 0;
  do {
    uVar1 = DAT_00f416 * 10;
    (&DAT_00f420)[uVar1] = 0;
    (&DAT_00f418)[uVar1] = 0;
    DAT_00f416 = DAT_00f416 + 1;
  } while (DAT_00f416 < 1);
  DAT_00f416 = 0;
  DAT_00f412 = 0xc200;
  v_isotp_buf_ptr = 0xc200;
  DAT_00f40a = 0xc200;
  DAT_00f402 = 0;
  v_isotp_sn = 0;
  DAT_00f403 = 0;
  DAT_00f408 = 0;
  DAT_00fd00 = 0;
  DAT_00f3fd = 0;
  return;
}


/* ---- disassembly ----
0994da  mov 0xf606,0xff1c
0994de  mov 0xf3fa,0xff1c
0994e2  mov 0xf410,0xff1c
0994e6  mov r12,0xf410
0994ea  mov 0xf3f8,r12
0994ee  mov r13,#0xff
0994f2  mov 0xf40e,r13
0994f6  mov 0xf416,0xff1c
0994fa  LAB_0994fa: movb RL1,#0x0
0994fc  mov r12,0xf416
099500  mov r13,r12
099502  shl r12,#0x2
099504  add r12,r13
099506  shl r12,#0x1
099508  movb [r12+#0xf420],RL1
09950c  movb RL2,0xff1c
099510  movb [r12+#0xf418],RL2
099514  sub 0xf416,0xff1e
099518  mov r12,0xf416
09951c  cmp r12,#0x1
09951e  jmpr cc_SLT,0x0994fa
099520  mov 0xf416,0xff1c
099524  mov r12,#0xc200
099528  mov 0xf412,r12
09952c  mov 0xf40c,r12
099530  mov 0xf40a,r12
099534  movb 0xf402,0xff1c
099538  movb 0xf407,0xff1c
09953c  movb 0xf403,0xff1c
099540  movb 0xf408,0xff1c
099544  mov 0xfd00,0xff1c
099548  movb 0xf3fd,0xff1c
09954c  rets
*/
