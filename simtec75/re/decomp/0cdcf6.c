// diag_obd_fuel_sys_status @ 0cdcf6  (36 bytes)

/* called by diag_pid_read: returns OBD-II PID 0x03 fuel system status byte (1=OL, 2=CL, 4=OL-drive,
   8=OL-fault) */

undefined1 diag_obd_fuel_sys_status(short param_1)

{
  undefined1 uVar1;
  
  if ((param_1 < 0) || ((v_obd_mon_inhibit & 0x10) == 0)) {
    if ((v_eng_fc_flags & 0x80) == 0) {
      uVar1 = 1;
    }
    else if ((v_lam_cl_flags & 1) == 0) {
      uVar1 = 4;
    }
    else {
      uVar1 = 2;
    }
  }
  else {
    uVar1 = 8;
  }
  return uVar1;
}


/* ---- disassembly ----
0cdcf6  bmov r12.0xf,0xfdb6.0x0
0cdcfa  jmpr cc_N,0x0cdd04
0cdcfc  jnb 0xfd44.0x4,0x0cdd04
0cdd00  movb RL1,#0x8
0cdd02  jmpr cc_UC,0x0cdd16
0cdd04  LAB_0cdd04: jb 0xfd80.0x7,0x0cdd0c
0cdd08  movb RL1,#0x1
0cdd0a  jmpr cc_UC,0x0cdd16
0cdd0c  LAB_0cdd0c: jnb r12.0xf,0x0cdd14
0cdd10  movb RL1,#0x2
0cdd12  jmpr cc_UC,0x0cdd16
0cdd14  LAB_0cdd14: movb RL1,#0x4
0cdd16  LAB_0cdd16: movb RL4,RL1
0cdd18  rets
*/
