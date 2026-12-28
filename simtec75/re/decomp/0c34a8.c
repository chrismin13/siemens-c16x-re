// lam_crank_diag_init @ 0c34a8  (100 bytes)

/* crank init: reload P0170 low-fuel delay 0xD6B6=cal 0x70722, heal O2/trim faults
   0x69/6A/6D/6F/70/74 */

void lam_crank_diag_init(void)

{
  v_lam_p0170_lowfuel_tmr = c_lam_p0170_lowfuel_dly;
  v_lam_oil_flags = v_lam_oil_flags & 0xfc7f;
  DAT_00f670 = 1;
  obd_fault_heal(0x69);
  DAT_00fdaa = DAT_00fdaa & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  obd_fault_heal(0x6d);
  DAT_00fdaa = DAT_00fdaa & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  obd_fault_heal(0x6a);
  DAT_00fdaa = DAT_00fdaa & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
  obd_fault_heal(0x74);
  DAT_00fdac = DAT_00fdac & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  obd_fault_heal(0x6f);
  DAT_00fdaa = DAT_00fdaa & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  obd_fault_heal(0x70);
  DAT_00fdac = DAT_00fdac & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  v_lam_oil_flags = v_lam_oil_flags & 0xffbf;
  DAT_00d6ba = 0;
  return;
}


/* ---- disassembly ----
0c34a8  bclr 0xfd52.0x7
0c34aa  mov r12,0x722
0c34ae  mov 0xd6b6,r12
0c34b2  bclr 0xfd52.0x8
0c34b4  bclr 0xfd52.0x9
0c34b6  mov r13,#0x1
0c34b8  mov 0xf670,r13
0c34bc  mov r12,#0x69
0c34c0  calls 0x0b7548
0c34c4  bmov 0xfdaa.0x9,0xfd9c.0x1
0c34c8  mov r12,#0x6d
0c34cc  calls 0x0b7548
0c34d0  bmov 0xfdaa.0xd,0xfd9c.0x1
0c34d4  mov r12,#0x6a
0c34d8  calls 0x0b7548
0c34dc  bmov 0xfdaa.0xa,0xfd9c.0x1
0c34e0  mov r12,#0x74
0c34e4  calls 0x0b7548
0c34e8  bmov 0xfdac.0x4,0xfd9c.0x1
0c34ec  mov r12,#0x6f
0c34f0  calls 0x0b7548
0c34f4  bmov 0xfdaa.0xf,0xfd9c.0x1
0c34f8  mov r12,#0x70
0c34fc  calls 0x0b7548
0c3500  bmov 0xfdac.0x0,0xfd9c.0x1
0c3504  bclr 0xfd52.0x6
0c3506  mov 0xd6ba,0xff1c
0c350a  rets
*/
