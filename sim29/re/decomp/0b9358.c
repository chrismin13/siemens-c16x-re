// cam_hold_adapt_ptr_init @ 0b9358  (34 bytes)

/* Power-on init: binds bank hold-duty table ptr (+0xBE -> 0xC2DE in / 0xC2FE ex; S75 twin 0aa346)
    */

void cam_hold_adapt_ptr_init(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  if (sVar1 == -0x3482) {
    uRam0f0c3c = 0xc2de;
  }
  if (sVar1 == -0x336c) {
    uRam0f0d52 = 0xc2fe;
  }
  return;
}


/* ---- disassembly ----
0b9358  mov r12,0xcdac
0b935c  cmp r12,#0xcb7e
0b9360  jmpr cc_NE,0x0b936a
0b9362  mov r4,#0xc2de
0b9366  mov [r12+#0xbe],r4
0b936a  LAB_0b936a: cmp r12,#0xcc94
0b936e  jmpr cc_NE,0x0b9378
0b9370  mov r4,#0xc2fe
0b9374  mov [r12+#0xbe],r4
0b9378  LAB_0b9378: rets
*/
