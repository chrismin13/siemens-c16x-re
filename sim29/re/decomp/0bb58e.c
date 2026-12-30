// cam_deadtime_meas_init @ 0bb58e  (16 bytes)

/* Power-on init of hydraulic dead-time measurement state (+0xA5/+0xA6 = 0) */

void cam_deadtime_meas_init(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0xa5U & 0x3fff) + 0xf0000) = 0;
  return;
}


/* ---- disassembly ----
0bb58e  mov r12,0xcdac
0bb592  movb RL4,#0x0
0bb594  movb [r12+#0xa6],RL4
0bb598  movb [r12+#0xa5],RL4
0bb59c  rets
*/
