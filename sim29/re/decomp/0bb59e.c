// cam_deadtime_meas_stop @ 0bb59e  (16 bytes)

/* Engine-stop reset of hydraulic dead-time measurement state (+0xA5/+0xA6 = 0) */

void cam_deadtime_meas_stop(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0xa5U & 0x3fff) + 0xf0000) = 0;
  return;
}


/* ---- disassembly ----
0bb59e  mov r12,0xcdac
0bb5a2  movb RL4,#0x0
0bb5a4  movb [r12+#0xa6],RL4
0bb5a8  movb [r12+#0xa5],RL4
0bb5ac  rets
*/
