// eng_fc_fault_force @ 0da22e  (126 bytes)

/* Every 100 ms (task 0x8A): 0xFD80.0 = 1 when any of a fixed list of faults is active, to protect
   the catalyst. Overrun then goes straight to fuel cut and stays there (0d9b86, 0d9d9c). The list:
   cruise monitor fault 0xFD3C.1, misfire flags 0xFD58.5 and .6, and faults 0x01, 0x04 (air mass),
   0x05 (manifold pressure), 0x06 (intake air), 0x07 (coolant), 0x15, 0x1A to 0x21, 0x32, 0x3E
   (throttle adaptation), 0x3F, 0x40, 0x41, 0x6E, 0x6F (rear oxygen sensor), 0x71, 0x72, 0x73, 0x75.
   The speed fault 0x13 (0xFDA0.3) is not in the list; the old comment was wrong there */

void eng_fc_fault_force(void)

{
  if ((((((((v_cru_flags & 2) == 0) && ((v_flt_present_bits & 2) == 0)) && ((DAT_00fda4 & 4) == 0))
        && (((DAT_00fdac & 0x20) == 0 && ((DAT_00fda0 & 0x4000) == 0)))) &&
       ((DAT_00fda0 & 0x8000) == 0)) &&
      ((((((DAT_00fda2 & 1) == 0 && ((DAT_00fda2 & 2) == 0)) &&
         (((DAT_00fda0 & 0x400) == 0 &&
          ((((DAT_00fda0 & 0x800) == 0 && ((DAT_00fda0 & 0x1000) == 0)) &&
           ((DAT_00fda0 & 0x2000) == 0)))))) &&
        (((DAT_00fdac & 2) == 0 && ((DAT_00fdaa & 0x4000) == 0)))) &&
       ((v_flt_present_bits & 0x20) == 0)))) &&
     (((((v_flt_present_bits & 0x10) == 0 && ((DAT_00fda4 & 0x8000) == 0)) &&
       (((DAT_00fda6 & 1) == 0 &&
        ((((DAT_00fda6 & 2) == 0 && ((DAT_00fdac & 8) == 0)) && ((DAT_00fdac & 4) == 0)))))) &&
      ((((DAT_00fda4 & 0x4000) == 0 && ((DAT_00fda0 & 0x20) == 0)) &&
       (((DAT_00fdaa & 0x8000) == 0 &&
        ((((v_misf_map_flags & 0x20) == 0 && ((v_misf_map_flags & 0x40) == 0)) &&
         (((v_flt_present_bits & 0x80) == 0 && ((v_flt_present_bits & 0x40) == 0)))))))))))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  v_eng_fc_flags = v_eng_fc_flags & 0xfffe | (PSW & 0x40) >> 6;
  return;
}


/* ---- disassembly ----
0da22e  jb 0xfd3c.0x1,0x0da2a0
0da232  jb 0xfd9e.0x1,0x0da2a0
0da236  jb 0xfda4.0x2,0x0da2a0
0da23a  jb 0xfdac.0x5,0x0da2a0
0da23e  jb 0xfda0.0xe,0x0da2a0
0da242  jb 0xfda0.0xf,0x0da2a0
0da246  jb 0xfda2.0x0,0x0da2a0
0da24a  jb 0xfda2.0x1,0x0da2a0
0da24e  jb 0xfda0.0xa,0x0da2a0
0da252  jb 0xfda0.0xb,0x0da2a0
0da256  jb 0xfda0.0xc,0x0da2a0
0da25a  jb 0xfda0.0xd,0x0da2a0
0da25e  jb 0xfdac.0x1,0x0da2a0
0da262  jb 0xfdaa.0xe,0x0da2a0
0da266  jb 0xfd9e.0x5,0x0da2a0
0da26a  jb 0xfd9e.0x4,0x0da2a0
0da26e  jb 0xfda4.0xf,0x0da2a0
0da272  jb 0xfda6.0x0,0x0da2a0
0da276  jb 0xfda6.0x1,0x0da2a0
0da27a  jb 0xfdac.0x3,0x0da2a0
0da27e  jb 0xfdac.0x2,0x0da2a0
0da282  jb 0xfda4.0xe,0x0da2a0
0da286  jb 0xfda0.0x5,0x0da2a0
0da28a  jb 0xfdaa.0xf,0x0da2a0
0da28e  jb 0xfd58.0x5,0x0da2a0
0da292  jb 0xfd58.0x6,0x0da2a0
0da296  jb 0xfd9e.0x7,0x0da2a0
0da29a  jb 0xfd9e.0x6,0x0da2a0
0da29e  jmpr cc_UC,0x0da2a4
0da2a0  LAB_0da2a0: bset 0xff10.0x6
0da2a2  jmpr cc_UC,0x0da2a6
0da2a4  LAB_0da2a4: bclr 0xff10.0x6
0da2a6  LAB_0da2a6: bmov 0xfd80.0x0,0xff10.0x6
0da2aa  rets
*/
