// sens_amb_temp_init @ 0ce612  (74 bytes)

/* called by sys_app_init: initializes modeled ambient temp 0xCB45 = min(NVM 0xCB44, IAT, ECT); uses
   CAN ambient 0xC786 if valid */

void sens_amb_temp_init(void)

{
  DAT_00e452 = 0;
  v_amb_stop_cnt = 0;
  if (v_iat < v_amb_temp) {
    v_amb_temp_model = v_iat;
  }
  else {
    v_amb_temp_model = v_amb_temp;
  }
  if (v_ect < v_amb_temp) {
    v_amb_temp_model = v_ect;
  }
  if (((DAT_00fd32 & 0x80) != 0) && ((DAT_00fd32 & 0x100) == 0)) {
    v_amb_temp = DAT_00c786;
    return;
  }
  v_amb_temp = v_amb_temp_model;
  return;
}


/* ---- disassembly ----
0ce612  mov 0xe452,0xff1c
0ce616  movb 0xcb46,0xff1c
0ce61a  movb RL1,0xcb4f
0ce61e  cmpb RL1,0xcb44
0ce622  jmpr cc_NC,0x0ce62a
0ce624  movb 0xcb45,RL1
0ce628  jmpr cc_UC,0x0ce632
0ce62a  LAB_0ce62a: movb RL1,0xcb44
0ce62e  movb 0xcb45,RL1
0ce632  LAB_0ce632: movb RL1,0xcb55
0ce636  cmpb RL1,0xcb44
0ce63a  jmpr cc_NC,0x0ce640
0ce63c  movb 0xcb45,RL1
0ce640  LAB_0ce640: jnb 0xfd32.0x7,0x0ce652
0ce644  jb 0xfd32.0x8,0x0ce652
0ce648  movb RL1,0xc786
0ce64c  movb 0xcb44,RL1
0ce650  rets
0ce652  LAB_0ce652: movb RL1,0xcb45
0ce656  movb 0xcb44,RL1
0ce65a  rets
*/
