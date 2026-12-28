// cam_load_fault_snap @ 0bf856  (32 bytes)

/* copy v_air_charge_sp -> v_cam_load (D402) and latch cam sensor faults (FD9C.2/.3 -> FD50.8) */

void cam_load_fault_snap(void)

{
  v_cam_load = v_air_charge_sp;
  if (((v_flt_present_bits & 4) == 0) && ((v_flt_present_bits & 8) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  v_cam_flags = v_cam_flags & 0xfcff | ((PSW & 0x40) >> 6) << 8;
  return;
}


/* ---- disassembly ----
0bf856  mov r12,0xe50a
0bf85a  mov 0xd402,r12
0bf85e  jb 0xfd9e.0x2,0x0bf868
0bf862  jb 0xfd9e.0x3,0x0bf868
0bf866  jmpr cc_UC,0x0bf86c
0bf868  LAB_0bf868: bset 0xff10.0x6
0bf86a  jmpr cc_UC,0x0bf86e
0bf86c  LAB_0bf86c: bclr 0xff10.0x6
0bf86e  LAB_0bf86e: bmov 0xfd50.0x8,0xff10.0x6
0bf872  bclr 0xfd50.0x9
0bf874  rets
*/
