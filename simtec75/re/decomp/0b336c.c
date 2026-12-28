// cam_fault_summary @ 0b336c  (34 bytes)

/* 0xFD3C.1 = one of the two cam sensors has a fault (0xFD9E.2 or 0xFD9E.3). When that changes it
   sets 0xFD44.7, which makes the list of fault-dependent switch-offs be worked out again (0b5eae)
    */

void cam_fault_summary(void)

{
  ushort uVar1;
  
  if (((v_flt_present_bits & 4) == 0) && ((v_flt_present_bits & 8) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar1 = (PSW & 0x40) >> 6;
  if ((bool)((byte)uVar1 ^ (byte)((v_cru_flags & 0x10) >> 4))) {
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  }
  v_cru_flags = v_cru_flags & 0xffed | uVar1 << 1 | uVar1 << 4;
  return;
}


/* ---- disassembly ----
0b336c  jb 0xfd9e.0x2,0x0b3376
0b3370  jb 0xfd9e.0x3,0x0b3376
0b3374  jmpr cc_UC,0x0b337a
0b3376  LAB_0b3376: bset 0xff10.0x6
0b3378  jmpr cc_UC,0x0b337c
0b337a  LAB_0b337a: bclr 0xff10.0x6
0b337c  LAB_0b337c: bmov 0xfd3c.0x1,0xff10.0x6
0b3380  bcmp 0xfd3c.0x1,0xfd3c.0x4
0b3384  jmpr cc_NN,0x0b3388
0b3386  bset 0xfd44.0x7
0b3388  LAB_0b3388: bmov 0xfd3c.0x4,0xfd3c.0x1
0b338c  rets
*/
