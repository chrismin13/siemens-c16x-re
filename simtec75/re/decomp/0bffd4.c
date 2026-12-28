// air_maf_crk_heal @ 0bffd4  (36 bytes)

/* heal P0100 (id 0x04) if P0335 crank fault active within 400 passes (D6D8 < 401) */

void air_maf_crk_heal(void)

{
  if (((v_flt_present_bits & 2) != 0) &&
     ((((v_flt_present_bits & 0x10) != 0 || ((v_air_flags & 0x10) != 0)) &&
      (v_maf_flt_ticks < 0x191)))) {
    obd_fault_heal(4);
    v_flt_present_bits = v_flt_present_bits & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
    v_air_flags = v_air_flags & 0xffef;
  }
  return;
}


/* ---- disassembly ----
0bffd4  jnb 0xfd9e.0x1,0x0bfff6
0bffd8  jb 0xfd9e.0x4,0x0bffe0
0bffdc  jnb 0xfd54.0x4,0x0bfff6
0bffe0  LAB_0bffe0: mov r12,0xd6d8
0bffe4  cmp r12,#0x190
0bffe8  jmpr cc_UGT,0x0bfff6
0bffea  mov r12,#0x4
0bffec  calls 0x0b7548
0bfff0  bmov 0xfd9e.0x4,0xfd9c.0x1
0bfff4  bclr 0xfd54.0x4
0bfff6  LAB_0bfff6: rets
*/
