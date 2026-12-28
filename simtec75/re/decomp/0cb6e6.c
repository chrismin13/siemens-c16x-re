// obd_fuel_sys_status_a @ 0cb6e6  (36 bytes)

/* called by 0c9408: returns OBD-II PID 0x03 fuel system status byte (1=OL, 2=CL, 4=OL-drive,
   8=OL-fault) */

undefined1 obd_fuel_sys_status_a(short param_1)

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
0cb6e6  bmov r12.0xf,0xfdb6.0x0
0cb6ea  jmpr cc_N,0x0cb6f4
0cb6ec  jnb 0xfd44.0x4,0x0cb6f4
0cb6f0  movb RL1,#0x8
0cb6f2  jmpr cc_UC,0x0cb706
0cb6f4  LAB_0cb6f4: jb 0xfd80.0x7,0x0cb6fc
0cb6f8  movb RL1,#0x1
0cb6fa  jmpr cc_UC,0x0cb706
0cb6fc  LAB_0cb6fc: jnb r12.0xf,0x0cb704
0cb700  movb RL1,#0x2
0cb702  jmpr cc_UC,0x0cb706
0cb704  LAB_0cb704: movb RL1,#0x4
0cb706  LAB_0cb706: movb RL4,RL1
0cb708  rets
*/
